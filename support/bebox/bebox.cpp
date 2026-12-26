#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <strings.h>

#include "../../user_io.h"
#include "../../spi.h"
#include "../../file_io.h"
#include "../../menu.h"
#include "../mac/mac_cdrom.h"
#include "bebox.h"
#include "bebox_enet.h"

static char nvram_cfg_path[1024] = {};

char is_bebox(void)
{
	static int type = 0;
	if (!type && (user_io_get_core_name(0)[0] || user_io_get_core_name(1)[0]))
	{
		type = (!strcasecmp(user_io_get_core_name(0), "BeBox") ||
		        !strcasecmp(user_io_get_core_name(1), "BeBox")) ? 1 : 2;
		if (type == 1)
		{
			sd_service = bebox_sd_service;
			core_poll = bebox_poll;
		}
	}
	return type == 1;
}

void bebox_remember_nvram(const char *name)
{
	snprintf(nvram_cfg_path, sizeof(nvram_cfg_path), "%s", name ? name : "");
}

void bebox_mount_nvram(const char *name)
{
	if (!is_bebox()) return;
	create_path(SAVE_DIR, CoreName2);
	user_io_set_index(BEBOX_NVRAM_SLOT);
	if (name && name[0])
		user_io_file_mount(name, BEBOX_NVRAM_SLOT, 1, BEBOX_NVRAM_SIZE);
	else
		user_io_file_mount("", BEBOX_NVRAM_SLOT);
}

void bebox_init(void)
{
	if (!is_bebox()) return;

	char path[1024];
	create_path(SAVE_DIR, CoreName2);
	if (nvram_cfg_path[0])
		snprintf(path, sizeof(path), "%s", nvram_cfg_path);
	else
		snprintf(path, sizeof(path), "%s/%s/nvram.sav", SAVE_DIR, CoreName2);

	nvram_cfg_path[0] = 0;
	user_io_set_index(BEBOX_NVRAM_SLOT);
	user_io_file_mount(path, BEBOX_NVRAM_SLOT, 1, BEBOX_NVRAM_SIZE);
	StoreIdx_S(BEBOX_NVRAM_SLOT, path);
}

void bebox_poll(void)
{
	if (!is_bebox()) return;
	bebox_enet_poll();
}

int bebox_sd_service(int disk, fileTYPE *f, int op, uint64_t lba, int sz, int ack)
{
	(void)f;
	if (!op || !is_bebox()) return 0;

	lba = (uint32_t)lba;
	if (mac_cdrom_active(disk) || (disk == BEBOX_CDROM_SLOT && lba >= MAC_CDROM_AUDIO_BLK))
	{
		static uint8_t buf[4096];
		if (!(op & 1) || sz > (int)sizeof(buf)) return -1;

		mac_cdrom_fill(disk, lba, buf, sz);
		EnableIO();
		spi_w(UIO_SECTOR_RD | ack);
		spi_block_write(buf, user_io_get_width(), sz);
		DisableIO();
		return 1;
	}

	return 0;
}
