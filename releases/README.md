# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`14e00c6`) plus `pr/enet-multicast-next-iigs`. Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases), [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases), and [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261216` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Improvements

- **NeXT, NeXT-Color & Apple IIgs Ethernet Multicast + NeXT `eth1` Guest-MAC RX (`support/next/next_enet.cpp`, `support/a2/iigs_uthernet2.cpp`, `pr/enet-multicast-next-iigs`)**: Forwards IEEE 802.3 multicast/group frames (`ethernet_set_mac_filter_mcast`) through kernel cBPF on `eth0`/`eth1` so the NeXT/NeXT-Color AT&T 7213 NIC multicast filter and the Apple IIgs Uthernet II W5100 Socket 0 MACRAW `S0_MR.MF` filter (EtherTalk / AppleTalk Phase 2 & mDNS) govern multicast acceptance, and enables promiscuous + BPF guest-MAC filtering on NeXT USB `eth1`.
- **Apple IIgs 4-Drive Floppy, 4-Unit SmartPort & `2MG`/`DC42` Protection (`Main_MiSTer` #1465, merged upstream)**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives; honors `2MG` `write_protected` (flags bit 31), exact `data_len`, `DC42` read-only HDD mounts, and synthesized WOZ `INFO` write-protect; and adds track-seam wrap decoding with per-sector checksum-masked writeback.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`Main_MiSTer` #1466, merged upstream)**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling, Raw 256 MiB `.od` MO & 8 x 64 KiB HDD Write Cache (`Main_MiSTer` #1461, #1462, #1463, merged upstream)**: Full NeXTSTEP SCSI/MO installation & write-coalescing support.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261216` | 1,489,832 B | `0485a4ef8b8e896bcc7beb22ebbd0033` | `fb27d72a76c82984839c326e69d13020432cebba32d9ee83463ad8aa8f647a6c` |
