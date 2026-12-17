# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`14e00c6`) plus our active Apple IIgs and NeXT enhancements (`#1468`, `pr/uio-sdstat-high-slots`, `pr/next-enet-cd-mo`, `pr/iigs-disk-sony-dc42-apm`, `pr/iigs-apm-automount`). Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases), [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases), and [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261216` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Improvements

- **Apple IIgs Uthernet II MACRAW Multicast & NeXT `eth1` Guest-MAC RX (`Main_MiSTer` #1468)**: Forwards IEEE 802.3 group/multicast frames (`ethernet_set_mac_filter_mcast`) to the Apple IIgs W5100 Socket 0 MACRAW `S0_MR.MF` filter (EtherTalk / AppleTalk Phase 2 & mDNS) and enables promiscuous + unicast/broadcast BPF guest-MAC filtering on NeXT USB `eth1`.
- **NeXT Promiscuous/macvlan RX Mode, CD-Extra LBA & `82,944B` MO Disambiguation (`pr/next-enet-cd-mo`)**: Dynamic `RX_PROMISCUOUS` (`guest_rx_mode == 3`) BPF detach with TX self-echo suppression, `macvlan` MAC validation/reopen, 60-byte minimum frame padding, CD-Extra multi-session LBA/`toc_fmt1` addressing, and `LCM(1024, 1296) = 82,944B` raw vs ECC MO disambiguation + 50 ms write flush.
- **High-Slot `UIO_SET_SDSTAT` (`S7–S9`, `pr/uio-sdstat-high-slots`)**: Sends 16-bit `UIO_SET_SDSTAT` for disk slots `index >= 7` with bit 7 reserved strictly for `img_readonly` (`0x80`) and slot bits shifted into `bits[15:8]` (`1u << (index + 1)`), keeping `S0–S6` unchanged.
- **Apple IIgs Sony 3.5" GCR `0x3F` Writeback, Writable 800K DC42 & Multi-Unit APM CD-ROM Auto-Mount (`pr/iigs-disk-sony-dc42-apm`, `pr/iigs-apm-automount`)**: Pairs `D5 AA 96` address headers with `D5 AA AD` (`0x3F` spare byte), validates 4-byte Sony GCR checksums, pads 3.5" tracks to exact speed-zone bit capacities, updates 800K `.dc42` header checksums on writeback, calls `iigs_unmount()` on OSD eject, and parses 512B/2048B Apple Partition Maps (`Apple_PRODOS` / `Apple_HFS`) auto-mounting multi-partition CD-ROMs across free Slot 7 units (`S0`, `S1`, `S7`, `S8`).
- **Apple IIgs 4-Drive Floppy, 4-Unit SmartPort & `2MG`/`DC42` Protection (`Main_MiSTer` #1465, merged upstream)**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives; honors `2MG` `write_protected` (flags bit 31), exact `data_len`, `DC42` read-only HDD mounts, and synthesized WOZ `INFO` write-protect; and adds track-seam wrap decoding with per-sector checksum-masked writeback.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`Main_MiSTer` #1466, merged upstream)**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling, Raw 256 MiB `.od` MO & 8 x 64 KiB HDD Write Cache (`Main_MiSTer` #1461, #1462, #1463, merged upstream)**: Full NeXTSTEP SCSI/MO installation & write-coalescing support.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261216` | 1,494,064 B | `1b7b99cc488e6f6174de16d42bf9f063` | `bae0de50acab827d7da234fad830cef322fde70dd3d2bf9922896cdbeef579a6` |
