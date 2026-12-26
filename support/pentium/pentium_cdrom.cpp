// Pentium-PC ATAPI CD-ROM slot: CUE/BIN, CHD, raw-sector translation, and TOC/CD-DA windows.

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <dirent.h>

#include "../../file_io.h"
#include "../../user_io.h"
#include "../../hardware.h"
#include "../chd/mister_chd.h"
#include "pentium.h"
#include "pentium_cdrom.h"

#define RAW_CACHE_FRAMES 8

struct pentium_cdrom_state
{
	int      active;
	int      is_chd;

	toc_t    toc;
	uint8_t *hunkbuf;
	int      hunknum;

	int      trk;
	uint32_t data_soff;
	uint64_t sectors;

	int64_t  rcache_base;
	uint32_t rcache_cnt;
	uint8_t  rcache[RAW_CACHE_FRAMES * 2352];

	int64_t  aframe_lba;
	uint8_t  aframe[2352];
};

static pentium_cdrom_state cd = {};

static uint32_t flat_sectors = 0;

static uint32_t layout_data_off(int is_mode2, uint32_t sec_size)
{
	if (sec_size == 2048) return 0;
	if (sec_size == 2336) return 8;
	return is_mode2 ? 24 : 16;
}

static int is_pvd_sig(const uint8_t *pvd)
{
	if (pvd[0] == 1 && !memcmp(pvd + 1, "CD001", 5)) return 1;
	if (!memcmp(pvd, "\x01\x43\x44\x52\x4f\x4d", 6)) return 1;
	return 0;
}

static int probe_track_pvd(cd_track_t *k, uint32_t soff)
{
	if ((k->end - k->start) <= 16) return 0;
	uint8_t pvd[8] = {};
	int frame = 16 + k->start + k->offset;
	if (cd.is_chd)
	{
		if (mister_chd_read_sector(cd.toc.chd_f, frame, 0, soff,
		                           sizeof(pvd), pvd, cd.hunkbuf, &cd.hunknum) != CHDERR_NONE)
			return 0;
	}
	else
	{
		if (!FileSeek(&k->f, (uint64_t)frame * (uint32_t)k->sector_size + soff, SEEK_SET))
			return 0;
		if (FileReadAdv(&k->f, pvd, sizeof(pvd)) != (int)sizeof(pvd))
			return 0;
	}
	return is_pvd_sig(pvd);
}

void pentium_cdrom_unmount(int index)
{
	if (index != PENTIUM_CDROM_SLOT) return;
	flat_sectors = 0;
	if (cd.is_chd && cd.toc.chd_f) chd_close(cd.toc.chd_f);
	for (int i = 0; i < cd.toc.last; i++)
		if (cd.toc.tracks[i].f.opened()) FileClose(&cd.toc.tracks[i].f);
	if (cd.hunkbuf) free(cd.hunkbuf);
	memset(&cd, 0, sizeof(cd));
	cd.rcache_base = -1;
	cd.aframe_lba  = -1;
}

uint64_t pentium_cdrom_size(int index)
{
	if (!pentium_cdrom_active(index)) return 0;
	return cd.sectors * 2048ULL;
}

int pentium_cdrom_active(int index)
{
	return is_pentium_pc() && index == PENTIUM_CDROM_SLOT && cd.active;
}

static void log_toc(const char *src)
{
	printf("[pentium-cd] %s, %d track(s), leadout %d, data track %d (%llu sectors, off +%u)\n",
	       src, cd.toc.last, cd.toc.end, cd.trk + 1,
	       (unsigned long long)cd.sectors, cd.data_soff);
	for (int i = 0; i < cd.toc.last; i++)
		printf("[pentium-cd]   track %2d %s start %6d end %6d raw %4d pregap %d\n",
		       i + 1, cd.toc.tracks[i].type == TT_CDDA ? "audio" : "data ",
		       cd.toc.tracks[i].start, cd.toc.tracks[i].end,
		       cd.toc.tracks[i].sector_size, cd.toc.tracks[i].pregap);
}

static int finish_mount(const char *src)
{
	cd.trk = -1;
	for (int i = 0; i < cd.toc.last; i++)
		if (cd.toc.tracks[i].type != TT_CDDA) { cd.trk = i; break; }
	if (cd.trk < 0)
	{
		cd.data_soff = 0;
		cd.sectors   = (uint64_t)cd.toc.end;
	}
	else
	{
		cd_track_t *k = &cd.toc.tracks[cd.trk];
		uint32_t soff = layout_data_off(k->type == TT_MODE2, (uint32_t)k->sector_size);
		if (k->type == TT_MODE2 && !probe_track_pvd(k, soff))
		{
			uint32_t alt = (k->sector_size == 2336) ? 0u : 16u;
			if (probe_track_pvd(k, alt)) soff = alt;
		}
		cd.data_soff = soff;
		cd.sectors   = (uint64_t)(k->end - k->start);
	}
	cd.rcache_base = -1;
	cd.rcache_cnt  = 0;
	log_toc(src);
	return PENTIUM_CDROM_HANDLED;
}

static int mount_chd(const char *name)
{
	memset(&cd.toc, 0, sizeof(cd.toc));
	if (mister_load_chd(name, &cd.toc) != CHDERR_NONE || !cd.toc.chd_f)
	{
		printf("[pentium-cd] failed to load chd %s\n", name);
		return PENTIUM_CDROM_REJECT;
	}
	cd.hunkbuf = (uint8_t *)malloc(cd.toc.chd_hunksize);
	if (!cd.hunkbuf) return PENTIUM_CDROM_REJECT;
	cd.hunknum = -1;
	cd.is_chd  = 1;
	return finish_mount("chd");
}

static uint32_t msf_field(const char *line)
{
	int m = 0, s = 0, f = 0;
	if (sscanf(line, "%*s %*d %d:%d:%d", &m, &s, &f) != 3) return 0;
	return (uint32_t)(m * 60 + s) * 75 + f;
}

static int open_cue_bin(fileTYPE *out, const char *cue_path, const char *rel_file)
{
	char clean_rel[512] = {};
	strncpy(clean_rel, rel_file, sizeof(clean_rel) - 1);
	for (char *p = clean_rel; *p; p++)
		if (*p == '\\') *p = '/';

	char fpath[1024] = {};
	strncpy(fpath, cue_path, sizeof(fpath) - 1);
	char *slash = strrchr(fpath, '/');
	if (slash)
		snprintf(slash + 1, sizeof(fpath) - (size_t)(slash + 1 - fpath), "%s", clean_rel);
	else
		snprintf(fpath, sizeof(fpath), "%s", clean_rel);

	if (FileOpen(out, fpath, 1)) return 1;

	// Case-insensitive lookup in the target directory for DOS/Windows CUE sheets.
	char dir_rel[1024] = {};
	const char *leaf = strrchr(fpath, '/');
	if (leaf)
	{
		size_t dlen = (size_t)(leaf - fpath);
		if (dlen < sizeof(dir_rel)) memcpy(dir_rel, fpath, dlen);
		leaf++;
	}
	else
	{
		leaf = fpath;
	}

	DIR *d = opendir(getFullPath(dir_rel));
	if (!d) return 0;

	int ok = 0;
	struct dirent *de;
	while ((de = readdir(d)) != NULL)
	{
		if (!strcasecmp(de->d_name, leaf))
		{
			char cand[1024] = {};
			if (dir_rel[0])
				snprintf(cand, sizeof(cand), "%s/%s", dir_rel, de->d_name);
			else
				snprintf(cand, sizeof(cand), "%s", de->d_name);
			ok = FileOpen(out, cand, 0);
			break;
		}
	}
	closedir(d);
	return ok;
}

static int mount_cue(const char *name)
{
	fileTYPE cue = {};
	if (!FileOpen(&cue, name)) return PENTIUM_CDROM_REJECT;
	int sz = cue.size > 65535 ? 65535 : (int)cue.size;
	char *txt = (char *)malloc(sz + 1);
	if (!txt) { FileClose(&cue); return PENTIUM_CDROM_REJECT; }
	FileReadAdv(&cue, txt, sz);
	FileClose(&cue);
	txt[sz] = 0;

	toc_t *t = &cd.toc;
	char rel_bin[512] = {};
	uint64_t fsize = 0;
	uint32_t file_base = 0;
	uint32_t synth = 0;
	uint32_t pending_pregap = 0;
	int      cur_type = -1;
	uint32_t cur_ss = 0;
	int      index0 = -1;
	int      prev_in_file = -1;
	int      bad = 0;

	char *line = strtok(txt, "\r\n");
	while (line && !bad)
	{
		while (*line == ' ' || *line == '\t') line++;
		if ((uint8_t)line[0] == 0xEF && (uint8_t)line[1] == 0xBB && (uint8_t)line[2] == 0xBF)
			line += 3;

		if (!strncasecmp(line, "FILE", 4))
		{
			if (prev_in_file >= 0)
			{
				cd_track_t *p = &t->tracks[prev_in_file];
				uint32_t ffr = (uint32_t)(fsize / (uint32_t)p->sector_size);
				uint32_t infile1 = (uint32_t)(p->start + p->offset);
				p->end = p->start + (int)(ffr > infile1 ? ffr - infile1 : 0);
				file_base = (uint32_t)p->end - synth;
			}
			char *q1 = strchr(line, '"');
			char *q2 = q1 ? strchr(q1 + 1, '"') : NULL;
			if (!q1 || !q2 || (q2 - q1) <= 1 ||
			    (!strcasestr(q2 + 1, "BINARY") && !strcasestr(q2 + 1, "MOTOROLA")))
			{
				printf("[pentium-cd] cue FILE unsupported: %s\n", line);
				bad = 1; break;
			}
			*q2 = 0;
			snprintf(rel_bin, sizeof(rel_bin), "%s", q1 + 1);
			fsize = 0;
			prev_in_file = -1;
		}
		else if (!strncasecmp(line, "TRACK", 5))
		{
			if (t->last >= 99) break;
			cur_type = -1; cur_ss = 0; index0 = -1;
			if      (strcasestr(line, "AUDIO"))      { cur_type = TT_CDDA;  cur_ss = 2352; }
			else if (strcasestr(line, "MODE1/2352")) { cur_type = TT_MODE1; cur_ss = 2352; }
			else if (strcasestr(line, "MODE1/2048")) { cur_type = TT_MODE1; cur_ss = 2048; }
			else if (strcasestr(line, "MODE2/2352")) { cur_type = TT_MODE2; cur_ss = 2352; }
			else if (strcasestr(line, "MODE2/2336")) { cur_type = TT_MODE2; cur_ss = 2336; }
			else { printf("[pentium-cd] cue TRACK unsupported: %s\n", line); bad = 1; }
		}
		else if (!strncasecmp(line, "PREGAP", 6))
		{
			int m = 0, s = 0, f = 0;
			if (sscanf(line, "%*s %d:%d:%d", &m, &s, &f) == 3)
				pending_pregap += (uint32_t)(m * 60 + s) * 75 + f;
		}
		else if (!strncasecmp(line, "INDEX", 5) && cur_type >= 0)
		{
			int idx = 0;
			sscanf(line, "%*s %d", &idx);
			if (idx == 0) index0 = (int)msf_field(line);
			else if (idx == 1)
			{
				uint32_t index1 = msf_field(line);
				cd_track_t *k = &t->tracks[t->last];
				memset(k, 0, sizeof(*k));
				if (!rel_bin[0] || !open_cue_bin(&k->f, name, rel_bin))
				{
					printf("[pentium-cd] cue references missing bin: %s\n", rel_bin[0] ? rel_bin : "?");
					bad = 1; break;
				}
				if (!fsize) fsize = (uint64_t)k->f.size;

				synth += pending_pregap;
				k->type        = (TrackType)cur_type;
				k->sector_size = (int)cur_ss;
				k->start       = (int)(file_base + synth + index1);
				k->offset      = (int)index1 - k->start;
				k->pregap      = (int)((index0 >= 0 ? index1 - (uint32_t)index0 : 0) + pending_pregap);
				k->indexes[0]  = (index0 >= 0) ? index0 : (int)index1;
				k->indexes[1]  = (int)index1;
				k->index_num   = 2;
				pending_pregap = 0;

				if (prev_in_file >= 0)
				{
					cd_track_t *p = &t->tracks[prev_in_file];
					uint32_t bound = (index0 >= 0) ? (uint32_t)index0 : index1;
					uint32_t p_in1 = (uint32_t)(p->start + p->offset);
					p->end = p->start + (int)(bound > p_in1 ? bound - p_in1 : 0);
				}
				prev_in_file = t->last;
				t->last++;
			}
		}
		line = strtok(NULL, "\r\n");
	}
	free(txt);

	if (!bad && prev_in_file >= 0)
	{
		cd_track_t *p = &t->tracks[prev_in_file];
		uint32_t ffr = (uint32_t)(fsize / (uint32_t)p->sector_size);
		uint32_t infile1 = (uint32_t)(p->start + p->offset);
		p->end = p->start + (int)(ffr > infile1 ? ffr - infile1 : 0);
	}
	if (bad || !t->last)
	{
		for (int i = 0; i < t->last; i++)
			if (t->tracks[i].f.opened()) FileClose(&t->tracks[i].f);
		memset(&cd.toc, 0, sizeof(cd.toc));
		if (!bad) printf("[pentium-cd] cue parse found no tracks (%s)\n", name);
		return PENTIUM_CDROM_REJECT;
	}
	t->end = t->tracks[t->last - 1].end;
	return finish_mount("cue");
}

static int probe_pvd(fileTYPE *f, uint32_t sec_size, uint32_t off)
{
	uint8_t pvd[8];
	if (!FileSeek(f, (uint64_t)16 * sec_size + off, SEEK_SET)) return 0;
	if (FileReadAdv(f, pvd, sizeof(pvd)) != (int)sizeof(pvd)) return 0;
	return is_pvd_sig(pvd);
}

static int mount_raw(const char *name)
{
	cd_track_t *k = &cd.toc.tracks[0];
	if (!FileOpen(&k->f, name)) return PENTIUM_CDROM_REJECT;

	static const struct { uint32_t ss, off; int m2; } cand[] = {
		{ 2048,  0, 0 },
		{ 2352, 16, 0 },
		{ 2336,  8, 1 },
		{ 2352, 24, 1 },
	};
	int found = -1;
	for (unsigned i = 0; i < sizeof(cand) / sizeof(cand[0]); i++)
	{
		if (probe_pvd(&k->f, cand[i].ss, cand[i].off)) { found = (int)i; break; }
	}

	if (found < 0)
	{
		static const uint8_t sync[12] =
			{ 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0 };
		uint8_t hdr[12] = {};
		FileSeek(&k->f, 0, SEEK_SET);
		FileReadAdv(&k->f, hdr, sizeof(hdr));
		if (!memcmp(hdr, sync, sizeof(sync))) found = 1;
	}

	if (found <= 0)
	{
		uint32_t n = (uint32_t)(k->f.size / 2048);
		FileClose(&k->f);
		memset(&cd, 0, sizeof(cd));
		cd.rcache_base = -1;
		cd.aframe_lba  = -1;
		flat_sectors   = n;
		return PENTIUM_CDROM_PASSTHRU;
	}

	k->type        = cand[found].m2 ? TT_MODE2 : TT_MODE1;
	k->sector_size = (int)cand[found].ss;
	k->start       = 0;
	k->offset      = 0;
	k->end         = (int)(k->f.size / k->sector_size);
	k->indexes[0]  = k->indexes[1] = 0;
	k->index_num   = 2;
	cd.toc.last    = 1;
	cd.toc.end     = k->end;
	return finish_mount("raw image");
}

int pentium_cdrom_mount(int index, const char *name)
{
	if (index != PENTIUM_CDROM_SLOT) return PENTIUM_CDROM_PASSTHRU;
	pentium_cdrom_unmount(index);

	int len = (int)strlen(name);
	int r;
	if (len > 4 && !strcasecmp(name + len - 4, ".chd"))      r = mount_chd(name);
	else if (len > 4 && !strcasecmp(name + len - 4, ".cue")) r = mount_cue(name);
	else                                                     r = mount_raw(name);

	if (r == PENTIUM_CDROM_HANDLED)
	{
		cd.active      = 1;
		cd.rcache_base = -1;
		cd.aframe_lba  = -1;
	}
	else if (r != PENTIUM_CDROM_PASSTHRU)
	{
		pentium_cdrom_unmount(index);
	}
	return r;
}

static void toc_entry(uint8_t *e, int ctl, int trk, uint32_t lba)
{
	uint32_t a = lba + 150;
	e[0] = (uint8_t)ctl;
	e[1] = (uint8_t)trk;
	e[2] = (uint8_t)(a / 4500);
	e[3] = (uint8_t)(a / 75 % 60);
	e[4] = (uint8_t)(a % 75);
	e[5] = (uint8_t)(lba >> 16);
	e[6] = (uint8_t)(lba >> 8);
	e[7] = (uint8_t)lba;
}

static void build_toc_page(uint8_t *toc_page)
{
	memset(toc_page, 0, 1024);
	int n = 0;
	if (cd.active)
	{
		for (int i = 0; i < cd.toc.last && i < 99; i++, n++)
			toc_entry(toc_page + 8 + 8 * n, cd.toc.tracks[i].type == TT_CDDA ? 0x10 : 0x14,
			          i + 1, (uint32_t)cd.toc.tracks[i].start);
		if (n == 0) return;
		toc_entry(toc_page + 8 + 8 * n,
		          cd.toc.tracks[n - 1].type == TT_CDDA ? 0x10 : 0x14, 0xAA,
		          (uint32_t)cd.toc.end);
	}
	else if (flat_sectors)
	{
		toc_entry(toc_page + 8, 0x14, 1, 0);
		toc_entry(toc_page + 16, 0x14, 0xAA, flat_sectors);
		n = 1;
	}
	else
	{
		return;
	}
	toc_page[0] = 1;
	toc_page[1] = (uint8_t)n;
	toc_page[2] = (uint8_t)(n + 1);
	toc_page[3] = 1;
}

static int audio_frame(uint32_t disc_lba)
{
	if (cd.aframe_lba == (int64_t)disc_lba) return 1;

	int ti = -1;
	for (int i = 0; i < cd.toc.last; i++)
	{
		if (cd.toc.tracks[i].type == TT_CDDA &&
		    (int)disc_lba >= cd.toc.tracks[i].start && (int)disc_lba < cd.toc.tracks[i].end)
		{
			ti = i;
			break;
		}
	}
	if (ti < 0) return 0;
	cd_track_t *k = &cd.toc.tracks[ti];

	if (cd.is_chd)
	{
		if (mister_chd_read_sector(cd.toc.chd_f, (int)disc_lba + k->offset, 0, 0,
		                           2352, cd.aframe, cd.hunkbuf, &cd.hunknum) != CHDERR_NONE)
			return 0;
		for (int i = 0; i < 2352; i += 2)
		{
			uint8_t x = cd.aframe[i];
			cd.aframe[i] = cd.aframe[i + 1];
			cd.aframe[i + 1] = x;
		}
	}
	else
	{
		diskled_on();
		if (!FileSeek(&k->f, (uint64_t)((int)disc_lba + k->offset) * (uint32_t)k->sector_size, SEEK_SET))
			return 0;
		if (FileReadAdv(&k->f, cd.aframe, 2352) != 2352) return 0;
	}
	cd.aframe_lba = (int64_t)disc_lba;
	return 1;
}

int pentium_cdrom_window(int index, uint64_t lba, uint8_t *buf, int sz)
{
	if (index != PENTIUM_CDROM_SLOT || lba < PENTIUM_CDROM_AUDIO_BLK) return 0;
	memset(buf, 0, (size_t)sz);
	if (lba >= PENTIUM_CDROM_TOC_BLK)
	{
		uint64_t byte_off = (lba - PENTIUM_CDROM_TOC_BLK) * 512ULL;
		if (byte_off < 1024ULL)
		{
			uint8_t toc_page[1024];
			build_toc_page(toc_page);
			int copy_len = (int)(1024ULL - byte_off);
			if (copy_len > sz) copy_len = sz;
			memcpy(buf, toc_page + byte_off, (size_t)copy_len);
		}
		return 1;
	}
	uint64_t off = (lba - PENTIUM_CDROM_AUDIO_BLK) * 512ULL;
	for (int pos = 0; pos < sz; )
	{
		uint32_t f = (uint32_t)(off / 2560ULL);
		uint32_t fo = (uint32_t)(off % 2560ULL);
		int n = (int)(2560u - fo);
		if (n > sz - pos) n = sz - pos;
		if (fo < 2352u && cd.active && audio_frame(f))
		{
			int m = (int)(2352u - fo);
			if (m > n) m = n;
			memcpy(buf + pos, cd.aframe + fo, (size_t)m);
		}
		pos += n;
		off += (uint64_t)n;
	}
	return 1;
}

void pentium_cdrom_fill(int index, uint64_t lba, uint8_t *buf, int sz)
{
	memset(buf, 0, (size_t)sz);
	if (index != PENTIUM_CDROM_SLOT || !cd.active) return;
	if (sz < 512 || (sz & 511) || sz > UIO_BUFFER_SIZE) return;
	if (cd.trk < 0) return;
	cd_track_t *k = &cd.toc.tracks[cd.trk];
	uint32_t ss = (uint32_t)k->sector_size;

	uint64_t byte_pos = lba * 512ULL;
	for (int pos = 0; pos < sz; )
	{
		uint64_t cd_lba = byte_pos >> 11;
		uint32_t off    = (uint32_t)(byte_pos & 2047ULL);
		int      n      = (int)(2048u - off);
		if (n > sz - pos) n = sz - pos;

		if (cd_lba >= cd.sectors) break;

		if (cd.is_chd)
		{
			int chd_lba = (int)cd_lba + k->start + k->offset;
			if (mister_chd_read_sector(cd.toc.chd_f, chd_lba, 0, cd.data_soff + off,
			                           n, buf + pos, cd.hunkbuf, &cd.hunknum) != CHDERR_NONE)
				memset(buf + pos, 0, (size_t)n);
		}
		else
		{
			uint64_t src_frame = (uint64_t)((int)cd_lba + k->start + k->offset);
			if (cd.rcache_base < 0 ||
			    src_frame < (uint64_t)cd.rcache_base ||
			    src_frame >= (uint64_t)cd.rcache_base + cd.rcache_cnt)
			{
				diskled_on();
				uint64_t max_frames = (uint64_t)k->f.size / ss;
				uint32_t want = RAW_CACHE_FRAMES;
				if (src_frame >= max_frames)
					want = 0;
				else if (src_frame + want > max_frames)
					want = (uint32_t)(max_frames - src_frame);

				cd.rcache_base = -1;
				cd.rcache_cnt  = 0;
				if (want && FileSeek(&k->f, src_frame * ss, SEEK_SET))
				{
					int got = FileReadAdv(&k->f, cd.rcache, (int)(want * ss));
					if (got >= (int)ss)
					{
						cd.rcache_base = (int64_t)src_frame;
						cd.rcache_cnt  = (uint32_t)got / ss;
					}
				}
			}

			if (cd.rcache_base >= 0 &&
			    src_frame >= (uint64_t)cd.rcache_base &&
			    src_frame < (uint64_t)cd.rcache_base + cd.rcache_cnt)
			{
				uint32_t idx = (uint32_t)(src_frame - (uint64_t)cd.rcache_base);
				memcpy(buf + pos, cd.rcache + idx * ss + cd.data_soff + off, (size_t)n);
			}
		}
		pos      += n;
		byte_pos += (uint64_t)n;
	}
}
