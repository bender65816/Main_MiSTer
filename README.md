# Main_MiSTer (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` host binary tracking upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`db3cdf2`, including merged Pentium-PC `#1490`, `#1499`, and `#1500`) plus pending upstream contributions on `integration` (`adec796`) — Pentium-PC OSD slot labels / MGL mount isolation / Reset settings unmount / Fixed-VHD footer handling, multi-data-track CUE/BIN CD-ROM support (`support/mac/`), BeBox and MacIIfx NVRAM auto-mount, and Apple IIgs 400K 3.5" / DC42 write-back / Sony GCR zone padding — compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Prebuilt Release Binary ([`releases/`](./releases))

- **Binary**: [`releases/MiSTer-bender_20261230`](./releases/MiSTer-bender_20261230) (`1,617,240` bytes, SHA-256 `116f8dc812df997e2aaa5fefce3fcbf38d2aeed9c6659c5b00bb8bf1952428e1`)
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
