
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:02:29Z

# 0x140034FA0 — dynamic initializer of the global at 0x141E15E60

candidate.cpp is complete and matches everything except one spot: the two zeroed pointers at +0x68/+0x70.
The original writes them as two `mov qword [..], rbp` after `lea rcx, tSecond`; our compiler merges them into
`xorps xmm0,xmm0; movdqu [..+0x68], xmm0` (SLP store merging). Tried plain members and a nested pair struct
with its own ctor; both merge. Layout (proved by the offsets): Object_140A14C00 at +0, two pointers, a second
Object_140A14C00 at +0x78, two pools {int, ptr, int, alignas(8) record[8]} at +0x160 and +0x1F8 whose cursor
is set to the first record after the loop, int -1 at +0x410, int 0 at +0xA64; atexit(0x1415B4620).
Fix the store merge and it should be EQUAL.
