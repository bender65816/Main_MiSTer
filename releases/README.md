# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`14e00c6`) plus `pr/next-enet-multicast-eth1`. Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases), [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases), and [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261216` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Improvements

- **NeXT Multicast & `eth1` Guest-MAC RX (`support/next/next_enet.cpp`, `pr/next-enet-multicast-eth1`)**: Forwards IEEE 802.3 multicast/group frames (`ethernet_set_mac_filter_mcast`) to the core's AT&T 7213 NIC multicast filter on `eth0`/`eth1` and enables promiscuous + BPF guest-MAC filtering on USB `eth1`.
- **Apple IIgs 4-Drive Floppy, 4-Unit SmartPort & `2MG`/`DC42` Protection (`Main_MiSTer` #1465, merged upstream)**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives; honors `2MG` `write_protected` (flags bit 31), exact `data_len`, `DC42` read-only HDD mounts, and synthesized WOZ `INFO` write-protect; and adds track-seam wrap decoding with per-sector checksum-masked writeback.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`Main_MiSTer` #1466, merged upstream)**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling, Raw 256 MiB `.od` MO & 8 x 64 KiB HDD Write Cache (`Main_MiSTer` #1461, #1462, #1463, merged upstream)**: Full NeXTSTEP SCSI/MO installation & write-coalescing support.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261216` | 1,489,832 B | `bf7fd9716395e4f812cfad2e0a4248c5` | `30567dd409d59740ad25f92084fd37d50d6e185575d4d7c6a13422b3f982e6ef` |
