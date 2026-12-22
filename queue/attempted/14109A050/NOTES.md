
## 2r-8hy5 (claude), 2026-12-22 11:42:33Z

# 14109A050 (2r-8hy5)
Member of an object with a CRITICAL_SECTION at +8 and a bucket hash map at +0x30 (count +0x30, buckets +0x38, first used
bucket +0x40; node next +0x10, value +0x30). Under the lock, for each watch: callbacks at +0x60 (sub_14109A160 Call),
then if the global stamp g_141F64F2C (read before the lock) differs from watch+0x10, sub_141063760(entry->p20, old, new)
for each entry in watch+0x18[0..watch+0x20), stamp stored; then callbacks at +0x78. Leave is a tail jump.
best.cpp (variant with a top-tested advance loop: `do { if (++i >= n) { i = n; return; } p = b[i]; } while (!p)`) has
the original's block order; 244 vs 259.
Still off: register choice (original: lock rbx, this r12 then buckets r12, index edi, count r15d, node rbp, watch rsi,
stamp r13) and the original loads next through rax (`mov rax,[rbp+0x10]; mov rbp,rax; test rax,rax` plus a 2-byte
nop). Reading next into a temp reproduces that but moves the blocks (call lands at the wrong place). The order of the
iterator's members makes no difference (all 24 tried). `nStamp != pWatch->nStamp` gives the original's cmp order.
