# Prebuilt MiSTer Binaries (`bender65816/Main_MiSTer`)

Ready-to-run ARM Linux `MiSTer` host binary built from upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`0d89452`) plus pending changes on `integration` (`bbb335a`), compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Installation on MiSTer SD Card

1. Back up your existing `/media/fat/MiSTer` binary on the MiSTer SD card.
2. Copy `MiSTer-bender-beta_20261226` to `/media/fat/MiSTer` (renamed to `MiSTer`).
3. Reboot MiSTer (or restart `MiSTer` over SSH).

## Included Pending Changes (Above Upstream `0d89452`)

- **Pentium-PC Core Support, DDR3 Ethernet Bridge & CD-ROM CUE/BIN/CHD + Red Book Translation (`support/pentium/`)**: Adds `is_pentium()`, the 64 KB DDR3 ring Ethernet bridge (`"PPCETH01"` at `0x1FF00000`, OSD `[12:10]`, `eth0`/`eth1`/`macvlan`/`tap0` for PCI `RTL8029AS` and ISA `0x300` `NE2000`), and ATAPI CD-ROM slot 4 (`SC4`) translation for `.cue`/`.bin` (`MODE1/2352`, `MODE1/2048`, `MODE2/2352`, `MODE2/2336`, single- and multi-BIN mixed-mode with `AUDIO` tracks, case-insensitive `.bin` lookup), `libchdr` `.chd`, and raw `2352`/`2336` images into 2048-byte sectors alongside virtual multi-track TOC (`0xC0000000`) and Red Book CD-DA audio (`0x80000000`) windows.
- **MacIIfx & BeBox NVRAM Auto-Mount (`support/maciifx/`, `support/bebox/`)**: Auto-mounts persistent NVRAM images (`/media/fat/saves/MacIIfx/MacIIfx.nvr` on slot 6, `/media/fat/saves/BeBox/nvram.sav` on slot 4).
- **Apple IIgs 400K 3.5" WOZ Conversion, DC42 Checksum Write-Back & Sony GCR Zone Padding (`support/a2/`)**: Adds 400K single-sided 3.5" ProDOS/2MG/DC42/DSK conversion and per-track write-back, live big-endian `dataChecksum` write-back for tagless 400K/800K DC42 images, read-only enforcement for optical HDD mounts, exact Sony speed-zone bit-capacity padding (`76928..51456` bits), and strict GCR header/data/checksum validation across 16,384-bit index-seam wraps.

## Checksums

| File | Size | MD5 | SHA-256 |
| --- | --- | --- | --- |
| `MiSTer-bender-beta_20261226` (`bbb335a`) | 1,608,808 B | `fb59c738d02691363da250d359e49bd4` | `c6f5f4d9b586a54ba1c22e63fb5ee38a775b6565e05ef5d0176d4397680753ef` |
