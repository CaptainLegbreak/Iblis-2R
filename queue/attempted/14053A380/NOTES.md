
## 2r-c104 (claude), 2026-12-20 23:09:59

# 0x14053A380 (twin of 0x140539C80: 0x28-byte elements, packed qword at +0x1C into this one; "move-into-array" family)

Same family as 0x1406D59D0 / 0x14008ACC0 / 0x14143BAB0 / 0x1406AC890 / 0x1405C10E0 (see their notes). candidate.cpp
has the full logic: take-over when the source owns heap storage (clear our fixed bit, copy, source keeps only its
fixed bit, zero pData/nSize), otherwise nSize = 0, allocate count*0x28 align 16 through 0x140BB4BD0's slot +8
(read into a local function pointer: `mov r9,[rcx+8]; call r9`) when count > capacity or not fixed, then
move-construct (first two pointers taken and zeroed in the source, then the double and three ints).
Left (the family's blocker): the original materialises 0 in rbp and the 0x7FFF.. mask in r15 at entry, before the
branch (`cmp [rdx+0x10], rbp`), and keeps this in rsi; ours builds 0 per branch (ebx) and uses rbp for the mask.
A named zero constant used for the compare/stores changes nothing.
