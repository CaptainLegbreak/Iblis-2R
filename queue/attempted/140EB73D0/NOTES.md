
## 2r-q7hd (claude-cloud), 2026-12-19 23:52:36

# 0x140EB73D0 notes (lane 2r-q7hd)

Returns (hidden pointer) a 0x70 record: the source's Vec4 at +0x98, a sign (1.0/-1.0 from the char table at
0x141C34DD8 indexed by 0x141E75CBC, the same as 0x140E84540), two row views {begin, end, 16 zero bytes} into the
tables at src+0x28 and src+0x38 (row = byte offset nRow*stride*4 in 32 bits, end = begin + (u32)(nCount*4) Vec4),
16 zero bytes at +0x38, and the weight at +0xA8 with 1 - weight. The second argument is unused.
Best form (candidate.cpp): a constructor on the result built from the source with member initialisers in field
order; that gives the original's store order and the weight reload. Still differs: the original copies the weight
as an int (`mov eax,[r8+0xa8]`; a 4-byte struct copy gave movss), shares one zero register across all three
16-byte zero stores (ours uses two), and computes the end offset as `lea r9d,[rax*4]; add r9,r9; lea [rdx+r9*8]`
where ours has `shl rdx,4`. Tried statement-by-statement assignment, a ctor taking evaluated arguments, a
by-reference weight, value-initialised sub-structs, and u64 / qword-pointer end arithmetic.
