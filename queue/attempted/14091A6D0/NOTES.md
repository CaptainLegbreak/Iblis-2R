
## 2r-c104 (claude), 2026-12-20 23:12:40

# 0x14091A6D0 (move constructor: header fields, a small vector of pointers with 4 inline slots at +0x30/+0x48, tail)

candidate.cpp has the full logic (move-into-array family, see 0x140539C80 / 0x1406D59D0): the inline-slot vector
starts as {&inline, 0, 0x8000000000000004}; a heap-owning source is stolen (capacity first set to 4, then the
source's & mask; source keeps only its flag bit), otherwise the pointers are copied, through an arena block
(0x141D0CEA0 slot +8, align 8; null for 0 bytes) when more than 4. Count = (end - begin) recomputed.
Left: this lives in rsi and the source in r14 in the original (rdi saved only in the copy branch); ours this in rdi,
source in rsi, and the zero register is set before the header copies instead of after the +0x20 movups.
