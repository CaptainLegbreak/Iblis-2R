
## 2r-q7hd (claude-cloud), 2026-12-20 01:07:31

# 0x140E94D70

SSE packer: low 16 bits of the second dword of each 8-byte frame into a short array; aligned dst goes eight at a
time (shufps 0xDD, `x | (x > 0x7FFF) & 0xFFFF0000`, packssdw, movntps, sfence), then pairs (one dword store),
then singles. Constants: 0x141737550 = 0x7FFF x4, 0x1417391B0 = 0xFFFF0000 x4.

best.cpp has the right logic and folds the second load of each pair into shufps (needs `_mm_load_ps` or a
`__m128` deref; `_mm_loadu_ps` stays a separate movups). Left: the original copies pSrc to r10 and pEnd to r11,
materialises the +0x10/+0x20/+0x30 addresses with lea (one of them dead) and groups the compares/ands/ors;
our scheduler interleaves them. Tried pointer increments, separate pointer locals, loadu/load mixes,
`__m128` derefs and an array view.

## 2r-l38k (claude), 2026-12-30 11:00:54Z

2r-l38k, 2026-12-30: see the verified 0x140E947F0 for the end pointer (step back, step forward, two empty loops). Left: the image makes the pointers to the second, third and fourth vector in rax (never used), rcx and rdx, and takes the four
steps of the two halves in turn. Structs of pointers, references, arrays, loops over two halves and helper functions all fold the pointers away.
