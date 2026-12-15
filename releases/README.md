# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`461d253`) plus our three open NeXT storage pull requests (#1461, #1462, #1463). Pair with the FPGA core bitstream in [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261214` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or run `killall MiSTer` over SSH).

*(Once `Main_MiSTer` PRs #1461–#1463 merge upstream, standard MiSTer updates will include all three features automatically.)*

## Included Improvements

- **Fixed-VHD Footer, 4.3BSD CHS Scaling & Formatting Windows (`Main_MiSTer` #1461)**: Strips trailing 512-byte `conectix` fixed-VHD footers on mount, guards 0-block `READ CAPACITY`, scales floor-rounded CHS geometry (`< 32,768` cylinders for 4.3BSD signed 16-bit `short fs_ncyl`), and serves `MODE SENSE (10)`, mode pages `0x02`/`0x08`, `READ DEFECT DATA (10)`, and `SYNCHRONIZE CACHE (10)`.
- **8 x 64 KiB Run-Coalescing HDD Write Cache (`Main_MiSTer` #1462)**: Coalesces bursts of 512-byte SCSI writes with read-overlap, 20 ms idle, 500 ms max-age, and unmount flushes.
- **Raw 256 MiB `.od` Magneto-Optical Support (`Main_MiSTer` #1463)**: Transparent `1024B <-> 1296B` Reed-Solomon encode/decode sector translation for standard raw `.od` images.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261214` | 1,477,432 B | `ea408aa5fe41a91e0c94b6d253cd3ac6` | `102e28a35b707417110b66de388db8ce0b6b1cc5be540fac469a020c882ba969` |
