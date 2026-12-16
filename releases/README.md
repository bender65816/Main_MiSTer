# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`d15d1b6`) plus our Apple IIgs and NeXT enhancements. Pair with the FPGA core bitstreams in [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases) and [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261216` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or run `killall MiSTer` over SSH).

## Included Improvements

- **Apple IIgs 4-Drive Floppy & 4-Unit SmartPort Support (`support/a2/iigs_disk.cpp`, `iigs_fmt.cpp`)**: Extends `slot_kind()` for Hard Disks 3–4 (`S7`/`S8`) and 3.5"/5.25" Drive 2 mounts (`S5`/`S6`) so `.po`/`.2mg`/`.dsk`/`.do`/`.nib` images convert to WOZ in RAM across all four floppy drives, with 3.5" track-seam wrap decoding and per-sector checksum-masked writeback.
- **Apple IIgs Uthernet II Slots 1–5 & W5100 TCP/UDP Offload (`support/a2/iigs_uthernet2*.cpp`)**: Supports `status[61:59]` (Slots 1–5 with `status[28:27]` fallback), atomic `Sn_IR` (`$0n02`) doorbell write-1-to-clear, and non-blocking POSIX TCP/UDP socket offload across W5100 Sockets 0–3.
- **NeXT Fixed-VHD Footer, 4.3BSD CHS Scaling, Raw 256 MiB `.od` MO & 8 x 64 KiB HDD Write Cache (`Main_MiSTer` #1461/#1463 merged, #1462 open)**: Full NeXTSTEP SCSI/MO installation & write-coalescing support.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261216` | 1,489,832 B | `4ae6bd1cdb7e9742031316edaf3ad9e1` | `a8d4d123e759a59d6e8c2a86f423cb74a106e4ea36f11e1eed4ae7df6d68a4c6` |
