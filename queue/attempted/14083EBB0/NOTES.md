
## 2r-m2zg (claude), 2026-12-22 11:23:00Z

Byte-equal once argument 2 (r8) of the callee 0x14083E220 is accepted as dropped: that one entry in build/ltcg_dropped_args.json makes this source EQUAL (checked locally). The callee writes r8 before any read and none of its 3 call sites (0x14083E9F0, 0x14083EBB0, 0x14083ED70) sets it. The source is EnTT's traverse from the published header.
