# Main_MiSTer (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` host binary tracking upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`0318591`, including merged Pentium-PC `#1490`/`#1499`/`#1500`/`#1502` and multi-data-track `mac_cdrom` `#1505`) plus pending upstream contributions on `integration` (`83b8c7c`) — Apple IIgs 400K 3.5" / DC42 write-back / Sony GCR zone padding and BeBox / MacIIfx NVRAM auto-mount — compiled warning-free with `arm-none-linux-gnueabihf-gcc 10.2.1` and verified on DE10-Nano hardware.

## Prebuilt Release Binary ([`releases/`](./releases))

- **Binary**: [`releases/MiSTer-bender_20270101`](./releases/MiSTer-bender_20270101) (`1,691,008` bytes, SHA-256 `7245ee3912eb0ea3250eb9a1d65360faf473eaa61a3a3582b06745b61155ced7`)
- **Release Notes & Checksums**: [`releases/README.md`](./releases/README.md)
- **When needed**: Use this binary when running companion beta cores or testing pending PR features until the next official dated `MiSTer_YYYYMMDD` release rolls out via `update_all`.
- **Companion FPGA Core Bitstreams**:
  - [`MiSTer-devel/Pentium-PC_MiSTer` `releases/`](https://github.com/MiSTer-devel/Pentium-PC_MiSTer/tree/main/releases)
  - [`bender65816/BeBox_MiSTer` `releases/`](https://github.com/bender65816/BeBox_MiSTer/tree/main/releases)
  - [`bender65816/MacIIfx_MiSTer` `releases/`](https://github.com/bender65816/MacIIfx_MiSTer/tree/main/releases)
  - [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases)

---

## Upstream Links

- MiSTer Wiki: [MiSTer-devel/Wiki_MiSTer](https://github.com/MiSTer-devel/Wiki_MiSTer/wiki) ([crawlable mirror](https://github-wiki-see.page/m/MiSTer-devel/Wiki_MiSTer/wiki))
- ARM Cross-Compiling Guide: [MiSTer Developer Docs](https://mister-devel.github.io/MkDocs_MiSTer/developer/mistercompile/#general-prerequisites-for-arm-cross-compiling)
