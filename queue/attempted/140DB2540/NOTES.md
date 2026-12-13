
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:03:12

# 0x140DB2540 (lane 2r-djd1)
Calls Update(fDelta) (vslot 0x80) on each child at +0xC8 whose +0x28 is set, for +0xC0 children.
candidate.cpp is 105/105; only the zero differs: the original makes it in eax (`xor eax,eax; mov edi,eax;
cmp [rcx+0xC0],eax`), ours zeroes edi directly (`xor edi,edi; cmp [rcx+0xC0],edi`). Tried for/do-while with a
guard, indexing twice, a pointer cursor and a const zero; none puts the zero in eax.
