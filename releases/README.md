# Prebuilt MiSTer Binaries (`bender65816/Main_MiSTer`)

Ready-to-run ARM Linux `MiSTer` host binary built from upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`db3cdf2`, including merged Pentium-PC `#1490`, `#1499`, and `#1500`) plus pending changes on `integration` (`adec796`), compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender_20261230` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Pending Changes (Above Upstream `db3cdf2`)

- **Pentium-PC OSD Slot Labels, MGL Isolation, Reset Settings & VHD Footer Handling (`menu.cpp`, `user_io.cpp`, `support/pentium/`)**: Displays OSD slot labels alongside mounted filenames, isolates MGL launches from persistent `.s<N>` drive saves, deletes empty `.s<N>` config files on unmount, unmounts/clears saved slots 0–5 on Reset settings, strips the 512-byte Connectix/Microsoft Fixed-VHD footer on IDE HDD slots (`2`, `3`, `5`), and rejects unsupported Dynamic/Differencing VHDs with an OSD notice.
- **Multi-Data-Track CUE/BIN CD-ROM Support for BeBox & Mac Cores (`support/mac/`)**: Strips host directory prefixes from CUE `FILE` entries, auto-pairs selected `.bin` images with matching sibling `.cue` sheets, aligns Track 1 `INDEX 01 00:02:00` CUE dumps (including non-ISO9660 HFS/APM/BFS discs via ECMA-130 `00:02:00` MSF headers), handles case-insensitive `.bin` lookup and UTF-8 BOMs, adds an 8-frame raw read cache, serves all data tracks in disc-LBA space on multi-session/hybrid discs (such as ISO/HFS/BFS images), and reports last-session metadata on multi-data-track TOC responses.
- **MacIIfx & BeBox NVRAM Auto-Mount (`support/maciifx/`, `support/bebox/`)**: Auto-mounts persistent NVRAM images (`/media/fat/saves/MacIIfx/MacIIfx.nvr` on slot 6, `/media/fat/saves/BeBox/nvram.sav` on slot 4).
- **Apple IIgs 400K 3.5" WOZ Conversion, DC42 Checksum Write-Back & Sony GCR Zone Padding (`support/a2/`)**: Adds 400K single-sided 3.5" ProDOS/2MG/DC42/DSK conversion and per-track write-back, live big-endian `dataChecksum` write-back for tagless 400K/800K DC42 images, read-only enforcement for optical HDD mounts, exact Sony speed-zone bit-capacity padding (`76928..51456` bits), and strict GCR header/data/checksum validation across 16,384-bit index-seam wraps.

## Checksums

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender_20261230` (`adec796`) | 1,617,240 B | `7186d255596842f11dcb973a09dd41ec` | `116f8dc812df997e2aaa5fefce3fcbf38d2aeed9c6659c5b00bb8bf1952428e1` |
