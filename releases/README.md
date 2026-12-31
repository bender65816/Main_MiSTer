# Prebuilt MiSTer Binaries (`bender65816/Main_MiSTer`)

Ready-to-run ARM Linux `MiSTer` host binary built from upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`6d95c53`, including all merged Pentium-PC PRs `#1490`, `#1499`, `#1500`, and `#1502`) plus pending changes on `integration` (`e55b50a`), compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender_20261231` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Pending Changes (Above Upstream `6d95c53`)

- **Multi-Data-Track CUE/BIN CD-ROM Support for BeBox & Mac Cores (`support/mac/`)**: Strips host directory prefixes from CUE `FILE` entries, auto-pairs selected `.bin` images with matching sibling `.cue` sheets, aligns Track 1 `INDEX 01 00:02:00` CUE dumps (including non-ISO9660 HFS/APM/BFS discs via ECMA-130 `00:02:00` MSF headers), handles case-insensitive `.bin` lookup and UTF-8 BOMs, adds an 8-frame raw read cache, serves all data tracks in disc-LBA space on multi-session/hybrid discs (such as ISO/HFS/BFS images), and reports last-session metadata on multi-data-track TOC responses.
- **MacIIfx & BeBox NVRAM Auto-Mount (`support/maciifx/`, `support/bebox/`)**: Auto-mounts persistent NVRAM images (`/media/fat/saves/MacIIfx/MacIIfx.nvr` on slot 6, `/media/fat/saves/BeBox/nvram.sav` on slot 4).
- **Apple IIgs 400K 3.5" WOZ Conversion, DC42 Checksum Write-Back & Sony GCR Zone Padding (`support/a2/`)**: Adds 400K single-sided 3.5" ProDOS/2MG/DC42/DSK conversion and per-track write-back, live big-endian `dataChecksum` write-back for tagless 400K/800K DC42 images, read-only enforcement for optical HDD mounts, exact Sony speed-zone bit-capacity padding (`76928..51456` bits), and strict GCR header/data/checksum validation across 16,384-bit index-seam wraps.

## Checksums

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender_20261231` (`e55b50a`) | 1,617,248 B | `a08a59b31e8d108171125fa3b6d1fdba` | `12447ef941bce7c5470179ade6d51019f83fc130f0e5cdbdb984571c75b7d8e9` |
