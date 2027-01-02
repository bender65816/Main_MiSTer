# Prebuilt MiSTer Binaries (`bender65816/Main_MiSTer`)

Ready-to-run ARM Linux `MiSTer` host binary built from upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`0318591`, including merged Pentium-PC `#1490`/`#1499`/`#1500`/`#1502` and multi-data-track `mac_cdrom` `#1505`) plus pending changes on `integration` (`83b8c7c`), compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender_20270101` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Pending Changes (Above Upstream `0318591`)

- **Apple IIgs 400K 3.5" WOZ Conversion, DC42 Checksum Write-Back & Sony GCR Zone Padding (`support/a2/`)**: Adds 400K single-sided 3.5" ProDOS/2MG/DC42/DSK conversion and per-track write-back, live big-endian `dataChecksum` write-back for tagless 400K/800K DC42 images, read-only enforcement for optical HDD mounts, exact Sony speed-zone bit-capacity padding (`76928..51456` bits), and strict GCR header/data/checksum validation across 16,384-bit index-seam wraps.
- **MacIIfx & BeBox NVRAM Auto-Mount (`support/maciifx/`, `support/bebox/`)**: Auto-mounts persistent NVRAM images (`/media/fat/saves/MacIIfx/MacIIfx.nvr` on slot 6, `/media/fat/saves/BeBox/nvram.sav` on slot 4).

## Checksums

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender_20270101` (`83b8c7c`) | 1,691,008 B | `a7bab50a41b11e7b91d2de438bb6d1f8` | `7245ee3912eb0ea3250eb9a1d65360faf473eaa61a3a3582b06745b61155ced7` |
