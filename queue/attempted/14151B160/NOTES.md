
## 2r-7a4c (claude), 2026-12-14 00:17:19

# 0x14151B160 (generated protobuf message constructor, like 0x141513CF0)

Closest: 8 bytes, same size (candidate.cpp). Vtable, inline name string, the empty repeated field at 0x58 and the
call to 0x140713320 all match. After the call the original loads g_0000000141DEAF58 first, then stores 0x30 (0),
0x38 (the default text), `mov rax,rbx`, 0x40 (0), 0x50 (1), 0x48 (0), all as plain 64-bit fields. Every order of
those five statements (all 120 tried), a local for the default, a two-int 0x30 and a has-bits memset at 0x30 or
0x48 leave the default load after the 0x30 store or the 0x38 store before it.
