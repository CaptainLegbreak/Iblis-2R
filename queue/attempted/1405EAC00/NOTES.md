
## 2r-c104 (claude), 2026-12-20 13:25:03

# 0x1405EAC00 (pool clear: count the 1024-bit in-use bitset at +0x1C010; if any, zero it, memset the 0x1000-byte
# index at +0x1C090 to -1, reset the 1024 0x70-byte slots at +0x10, zero +0x1D098 (qword) and +0x210A8 (dword))

Counting loop: `n = test(i) ? n + 1 : n` with an unsigned loop counter (jb) and a sign-extended word index
(movsxd), bit as `(unsigned char)i & 0x3F` and `bt`; `memset(aIndex, -1, 0x1000)`. The candidate gets the bitset
clear and memset right; the count loop differs in register use.
The slot reset is the hard part: the original has a /GS cookie (0xA0 frame, a 0x70-byte local at rsp+0x20, so a
local Slot object with array members), writes slot 0 with movaps (16-byte aligned), builds the 16-byte key at +0x30
through a zeroed stack temp ({qword 0, dword 0, word 0}), then copies slot 0 over the other 1023 with one overlapping
`rep movsq` (rcx = 0x37F2, rdi = slot 1). Tried: assigning Slot() per element, a named default Slot assigned in a
loop / range-for, placement `new (aSlots) Slot[1024]()`, 16-byte aligned Slot/Key. None gives the rep movsq.
