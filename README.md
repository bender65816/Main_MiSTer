# Main_MiSTer (`bender65816/Main_MiSTer`)

Prebuilt ARM Linux `MiSTer` host binary tracking upstream [`MiSTer-devel/Main_MiSTer`](https://github.com/MiSTer-devel/Main_MiSTer) (`985a386`) plus pending upstream contributions — [`#1474`](https://github.com/MiSTer-devel/Main_MiSTer/pull/1474) (upcoming BeBox core support, DEC 21040 Ethernet bridge, and SCSI CD-ROM translation) and queued Apple IIgs 400K 3.5" / DC42 write-back / Sony GCR zone padding improvements — built with `arm-none-linux-gnueabihf-gcc 10.2.1` (0 warnings) and verified on DE10-Nano hardware.

## Prebuilt Release Binary ([`releases/`](./releases))

- **Binary**: [`releases/MiSTer-bender-beta_20261218`](./releases/MiSTer-bender-beta_20261218) (`1,498,040` bytes, SHA-256 `471aa260aa4ef8850d78b7e8d76f3636a2764682f0a7200a69436456e67a0254`)
- **Release Notes & Checksums**: [`releases/README.md`](./releases/README.md)
- **When needed**: Use this binary when testing pending PR features or until the next official dated `MiSTer_YYYYMMDD` release rolls out via `update_all`.
- **Companion FPGA Core Bitstreams**:
  - [`bender65816/Apple-IIgs_MiSTer` `releases/`](https://github.com/bender65816/Apple-IIgs_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT_MiSTer` `releases/`](https://github.com/bender65816/NeXT_MiSTer/tree/builds/releases)
  - [`bender65816/NeXT-Color_MiSTer` `releases/`](https://github.com/bender65816/NeXT-Color_MiSTer/tree/builds/releases)

---

## Upstream Links

- MiSTer Wiki: [MiSTer-devel/Wiki_MiSTer](https://github.com/MiSTer-devel/Wiki_MiSTer/wiki) ([crawlable mirror](https://github-wiki-see.page/m/MiSTer-devel/Wiki_MiSTer/wiki))
- ARM Cross-Compiling Guide: [MiSTer Developer Docs](https://mister-devel.github.io/MkDocs_MiSTer/developer/mistercompile/#general-prerequisites-for-arm-cross-compiling)
