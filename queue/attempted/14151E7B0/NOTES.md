
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:39:33

# 0x14151E7B0 protobuf-style message constructor (vtable 0x141820FB8, inline string at 0x08)

best.cpp is the same length with only store order different (11 bytes): the original stores the zero qword at 0x30
right after loading the shared default string (g_141DEAF58), before the four default stores at 0x38..0x50, then
`mov rax,rbx`, then zeros 0x58 and 0x60. Ours moves the 0x30 store down next to the other zeros.
Tried: reordering the body, two dwords (has-bits plus cached size), memset of 0x58..0x67. Base-class vtable and a local
for the default are needed (copied from the 0x141429B30 match).
