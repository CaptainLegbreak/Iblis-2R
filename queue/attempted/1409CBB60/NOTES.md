
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:01:17Z

# 0x1409CBB60 (lane 2, 2r-s48u)
Reset of the object 0x1409CBAD0 clears: counters at +0xB0..+0x150 and +0x194 (unaligned qword, pack 4), each
slot's 8-byte range at +0x14 (unaligned), +0x168, a call to 0x1409CBAD0 when +0x170 is set, and five counters in
each child. The object stays in r11 across the call, so candidate.cpp uses the r8-r11 technique (verified body of
0x1409CBAD0 noinline in an unnamed namespace; the copy is 141 bytes equal).
Best: 9 bytes differ. The original keeps the slot cursor in rcx (overwriting pObject, then reading the size
through r11) and the end in rdx; ours swaps the two. Tried a range-for over a {pData, nSize} array (gives the
original's load placement), end() through begin(), and an explicit begin/end loop (worse).
