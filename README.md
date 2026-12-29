# Main_MiSTer (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` host binary tracking upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`089b77f`, including merged Pentium-PC `#1490` and `#1499`) plus pending upstream contributions on `integration` (`5838cae`) — Pentium-PC per-device NIC MAC hashing, OSD slot labels / MGL mount isolation / Reset settings unmount, and Fixed-VHD footer stripping / Dynamic VHD rejection, multi-data-track CUE/BIN CD-ROM support (`support/mac/`), BeBox and MacIIfx NVRAM auto-mount, and Apple IIgs 400K 3.5" / DC42 write-back / Sony GCR zone padding — compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Prebuilt Release Binary ([`releases/`](./releases))

- **Binary**: [`releases/MiSTer-bender_20261229`](./releases/MiSTer-bender_20261229) (`1,617,000` bytes, SHA-256 `0cb7a28c0e3d6f355e68454a1e5e6bfbcc91fdeb7bdf48f222c7e5b668b2cc35`)
- **Release Notes & Checksums**: [`releases/README.md`](./releases/README.md)
- **When needed**: Use this binary when running companion beta cores or testing pending PR features until the next official dated `MiSTer_YYYYMMDD` release rolls out via `update_all`.
- **Companion FPGA Core Bitstreams**:
  - [`bender65816/Pentium-PC_MiSTer` `releases/`](https://github.com/bender65816/Pentium-PC_MiSTer/tree/main/releases)
  - [`bender65816/BeBox_MiSTer` `releases/`](https://github.com/bender65816/BeBox_MiSTer/tree/main/releases)
  - [`bender65816/MacIIfx_MiSTer` `releases/`](https://github.com/bender65816/MacIIfx_MiSTer/tree/main/releases)
  - [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases)

---

## Upstream Links

- MiSTer Wiki: [MiSTer-devel/Wiki_MiSTer](https://github.com/MiSTer-devel/Wiki_MiSTer/wiki) ([crawlable mirror](https://github-wiki-see.page/m/MiSTer-devel/Wiki_MiSTer/wiki))
- ARM Cross-Compiling Guide: [MiSTer Developer Docs](https://mister-devel.github.io/MkDocs_MiSTer/developer/mistercompile/#general-prerequisites-for-arm-cross-compiling)
