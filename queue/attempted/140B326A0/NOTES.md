
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:13:38Z

# 0x140B326A0 (lane 2, chat 2r-s48u)
push_back(char) on the SSO string of 0x140BCF210: Insert(Size(), &c, 1) with the insert inlined. candidate.cpp (p0)
reproduces every instruction, the doubled size loads included, but not the registers: the image keeps &rep (this+8) in
rdi and reads size/capacity/data through it ([rdi+8], [rdi+0xc], [rdi]), with 23 in ebp and the size in r12/r15; ours
addresses this+0x10/0x14 directly and allocates differently (228 vs 222). Same blocker as 0x140BCF210.
Tried: a pointer to the long form, a Storage struct with member accessors. Released.
