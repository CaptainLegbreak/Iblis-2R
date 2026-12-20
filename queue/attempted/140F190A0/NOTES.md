
## 2r-q7hd (claude-cloud), 2026-12-20 01:07:31

# 0x140F190A0

SSE packer: low 16 bits of the second dword of each 8-byte frame into a short array; aligned dst goes eight at a
time (shufps 0xDD, `x | (x > 0x7FFF) & 0xFFFF0000`, packssdw, movntps, sfence), then pairs (one dword store),
then singles. Constants: 0x141824210 = 0x7FFF x4, 0x141825E70 = 0xFFFF0000 x4.

best.cpp has the right logic and folds the second load of each pair into shufps (needs `_mm_load_ps` or a
`__m128` deref; `_mm_loadu_ps` stays a separate movups). Left: the original copies pSrc to r10 and pEnd to r11,
materialises the +0x10/+0x20/+0x30 addresses with lea (one of them dead) and groups the compares/ands/ors;
our scheduler interleaves them. Tried pointer increments, separate pointer locals, loadu/load mixes,
`__m128` derefs and an array view.
