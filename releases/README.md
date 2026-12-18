# Prebuilt MiSTer Binaries (`bender65816/Main_MiSTer`)

Ready-to-run ARM Linux `MiSTer` host binary built from upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`985a386`) plus pending changes on `integration` (`3037752`), compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases), [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases), and [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases) until the next official dated `MiSTer_YYYYMMDD` release rolls out via `update_all`.

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261218` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Pending Changes (Above Upstream `985a386`)

- **BeBox Core Support, DEC 21040 Ethernet Bridge & SCSI CD-ROM Translation ([`Main_MiSTer` #1474](https://github.com/MiSTer-devel/Main_MiSTer/pull/1474) [open])**: Adds `support/bebox/` (`is_bebox()`, `bebox_poll()`, `bebox_sd_service()`), the 64 KB DDR3 ring Ethernet bridge (`"BBXETH01"` at `0x1FF00000`, OSD `[23:21]`, `eth0`/`eth1`/`macvlan`/`tap0`), and SCSI CD-ROM slot 1 CUE/BIN/CHD & CD-DA translation with RAM zero-fill for flat-ISO `"MCDA"` probes.
- **Apple IIgs 400K 3.5" WOZ Conversion, DC42 Checksum Write-Back & Sony GCR Zone Padding (`support/a2/`, queued PR)**: Adds 400K single-sided 3.5" ProDOS/2MG/DC42/DSK conversion and per-track write-back, live big-endian `dataChecksum` write-back for tagless 400K/800K DC42 images, read-only enforcement for optical HDD mounts, exact Sony speed-zone bit-capacity padding (`76928..51456` bits), and strict GCR header/data/checksum validation across 16,384-bit index-seam wraps.

## Included Upstream Improvements

- **NeXT & NeXT-Color Promiscuous/macvlan/Reset Ethernet, CD-Extra LBA & MO/HDD `dup`-fd Flush (`Main_MiSTer` #1470 [merged])**: Dynamic `RX_PROMISCUOUS` (`guest_rx_mode == 3`) cBPF detach with TX self-echo suppression, `macvlan` non-zero unicast MAC validation & dynamic reopen, `TX_WPTR` core-reset resync, 60-byte minimum frame padding, CD-Extra multi-session LBA/`toc_fmt1` addressing, `LCM(1024, 1296) = 82,944B` raw vs ECC MO disambiguation + 50 ms write flush, and `dup()`-fd safe unmount/swap flushes in `next_disk` and `next_mo`.
- **Apple IIgs Uthernet II MACRAW Multicast & NeXT `eth1` Guest-MAC RX (`Main_MiSTer` #1468 [merged])**: Forwards IEEE 802.3 group/multicast frames (`ethernet_set_mac_filter_mcast`) to the Apple IIgs W5100 Socket 0 MACRAW `S0_MR.MF` filter (EtherTalk / AppleTalk Phase 2 & mDNS) and enables promiscuous + unicast/broadcast BPF guest-MAC filtering on NeXT USB `eth1`.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`Main_MiSTer` #1466 [merged])**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **Apple IIgs 4-Drive Floppy, 4-Unit SmartPort & `2MG`/`DC42` Protection (`Main_MiSTer` #1465 [merged])**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives; honors `2MG` `write_protected` (flags bit 31), exact `data_len`, `DC42` read-only HDD mounts, and synthesized WOZ `INFO` write-protect; and adds track-seam wrap decoding with per-sector checksum-masked writeback.
- **NeXT Raw 256 MiB `.od` Magneto-Optical Support (`Main_MiSTer` #1463 [merged])**: Transparent `1024B <-> 1296B` Canon OMD-5010 Reed-Solomon sector translation.
- **NeXT 8 x 64 KiB HDD Write-Coalescing Cache (`Main_MiSTer` #1462 [merged])**: Coalesces 512-byte synchronous SCSI writes across 8 x 64 KiB runs per HDD unit (`SC0..SC2`) with `SYNCHRONIZE CACHE` (`0x35`), mount/unmount, and idle timer flushes.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling & Formatting SCSI Responses (`Main_MiSTer` #1461 [merged])**: Strips trailing 512-byte `"conectix"` fixed-VHD footers, scales CHS geometry (`< 32,768` cylinders) for 4.3BSD `newfs`, and adds SCSI target responses for `disk(8)` / `BuildDisk.app` formatting.

## Checksums

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261218` (`3037752`) | 1,498,040 B | `bbe3f5f720691fb98c91d39f3b78b7e1` | `471aa260aa4ef8850d78b7e8d76f3636a2764682f0a7200a69436456e67a0254` |
