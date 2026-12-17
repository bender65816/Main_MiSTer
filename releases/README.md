# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`14e00c6`) plus our active Apple IIgs and NeXT enhancements (`#1468` and `pr/next-enet-cd-mo`). Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases), [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases), and [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261217` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Improvements

- **Apple IIgs Uthernet II MACRAW Multicast & NeXT `eth1` Guest-MAC RX (`Main_MiSTer` #1468)**: Forwards IEEE 802.3 group/multicast frames (`ethernet_set_mac_filter_mcast`) to the Apple IIgs W5100 Socket 0 MACRAW `S0_MR.MF` filter (EtherTalk / AppleTalk Phase 2 & mDNS) and enables promiscuous + unicast/broadcast BPF guest-MAC filtering on NeXT USB `eth1`.
- **NeXT Promiscuous/macvlan/Reset Ethernet, CD-Extra LBA & MO/HDD `dup`-fd Flush (`pr/next-enet-cd-mo`)**: Dynamic `RX_PROMISCUOUS` (`guest_rx_mode == 3`) BPF detach with TX self-echo suppression, `macvlan` MAC validation/reopen, `TX_WPTR` core-reset resync, 60-byte minimum frame padding, CD-Extra multi-session LBA/`toc_fmt1` addressing, `LCM(1024, 1296) = 82,944B` raw vs ECC MO disambiguation + 50 ms write flush, and `dup()`-fd safe unmount/swap flushes in `next_disk` and `next_mo`.
- **Apple IIgs 4-Drive Floppy, 4-Unit SmartPort & `2MG`/`DC42` Protection (`Main_MiSTer` #1465, merged upstream)**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives; honors `2MG` `write_protected` (flags bit 31), exact `data_len`, `DC42` read-only HDD mounts, and synthesized WOZ `INFO` write-protect; and adds track-seam wrap decoding with per-sector checksum-masked writeback.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`Main_MiSTer` #1466, merged upstream)**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling, Raw 256 MiB `.od` MO & 8 x 64 KiB HDD Write Cache (`Main_MiSTer` #1461, #1462, #1463, merged upstream)**: Full NeXTSTEP SCSI/MO installation & write-coalescing support.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261217` | 1,489,832 B | `e05fbcf5a83c4ef90f735fcf87ce12bf` | `4bb3df5011326987d23a0c199b50f2e0caab4c4e2f381e5eab90db818c65011d` |
