
## 2r-7a4c (claude), 2026-12-21 03:43:12Z

# 1408FA3A0: record copy constructor

Layout: ints at 0/4/8; a short string at 0x10 (String_14057C5C0: inline buffer 20, capacity 0x13 after the
0xF default, reserve 0x14005CEC0 then memcpy); a small array of 16-byte weak handles at 0x40 (4 in place at 0x58,
capacity 0x8000000000000004), copied from [begin, begin+count) with each handle made strong when its count is
non-zero (CAS loop like 0x140090FE0), allocation via 0x140BB4BD0 slot 1 when more than 4.

candidate.cpp is 363 B against 379 and matches the structure. Open differences:
- rsi/r14 swapped (this vs the length/count);
- the allocator call: the original sets rcx first and calls through rax (`mov rax,[rax]; call [rax+8]`), ours
  loads the vtable into r9;
- the copy loop: the original keeps dst-src and src-dst offsets (r8, r9) and reads the source pRep as
  [dst + (src0-dst0) + 8]; ours reads [rbx+8]. Tried an init-list copy ctor and indexing dst from the source
  position (386 B).
- the array init stores go capacity, count, pData (now matched by writing them in that order).
