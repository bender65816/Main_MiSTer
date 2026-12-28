# Main_MiSTer (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` host binary tracking upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`e20e32f`, including merged Pentium-PC `#1490`) plus pending upstream contributions on `integration` (`4d71dbd`) — Pentium-PC `x86_share` shared folder support and per-device NIC MAC hashing, multi-data-track CUE/BIN CD-ROM support (`support/mac/`), BeBox and MacIIfx NVRAM auto-mount, and Apple IIgs 400K 3.5" / DC42 write-back / Sony GCR zone padding — compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Prebuilt Release Binary ([`releases/`](./releases))

- **Binary**: [`releases/MiSTer-bender_20261228`](./releases/MiSTer-bender_20261228) (`1,617,000` bytes, SHA-256 `2e8c84c4c801de1de94e4b9bb37a508e6649877a81a26d618ec7d1ebc97e5f72`)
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
