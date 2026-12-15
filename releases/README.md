# Prebuilt `Main_MiSTer` Binary (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` binary built from upstream `MiSTer-devel/Main_MiSTer` (`d15d1b6`, which now includes merged PRs #1461 and #1463) plus our open NeXT disk write-coalescing cache pull request (#1462). Pair with the FPGA core bitstream in [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases).

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261215` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or run `killall MiSTer` over SSH).

*(Once `Main_MiSTer` PR #1462 merges upstream, standard MiSTer updates will include all three features automatically.)*

## Included Improvements

- **Fixed-VHD Footer, 4.3BSD CHS Scaling & Formatting Windows (`Main_MiSTer` #1461 — merged upstream)**: Strips trailing 512-byte `conectix` fixed-VHD footers on mount, guards 0-block `READ CAPACITY`, scales floor-rounded CHS geometry (`< 32,768` cylinders for 4.3BSD signed 16-bit `short fs_ncyl`), and serves `MODE SENSE (10)`, mode pages `0x02`/`0x08`, `READ DEFECT DATA (10)`, and `SYNCHRONIZE CACHE (10)`.
- **Raw 256 MiB `.od` Magneto-Optical Support (`Main_MiSTer` #1463 — merged upstream)**: Transparent `1024B <-> 1296B` Reed-Solomon encode/decode sector translation for standard raw `.od` images.
- **8 x 64 KiB Run-Coalescing HDD Write Cache (`Main_MiSTer` #1462 — open PR)**: Coalesces bursts of 512-byte SCSI writes with read-overlap, `SYNCHRONIZE CACHE` (`0x35`), 20 ms idle, 500 ms max-age, and unmount flushes.

## Checksum

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261215` | 1,481,528 B | `119468f883755c3d3a9982922c5e3e12` | `d290d66977699b466602caee30bfdbb513e158686be1e6365f1424aca7507274` |
