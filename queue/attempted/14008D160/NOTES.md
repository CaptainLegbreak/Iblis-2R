
## 2r-l16f (claude), 2026-12-22 08:26:38Z

# 0x14008D160 (lane 16, chat 2r-l16f)
Source is done: EQUAL as soon as build/ltcg_dropped_args.json has 0x140BBA110 [0]. That callee (opens a UTF-8 path through the
shell) writes rcx before it reads it, and none of its five call sites (0x14008D1BC, 0x1404E2A74, 0x1406778A7, 0x140D3C148,
0x140D553A8) sets it. The import slot 0x1415DCDE8 is ShowWindow: its other sites pass a window and 5, 6 or 9 (show, minimise, restore).
