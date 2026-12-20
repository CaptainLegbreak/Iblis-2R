
## 2r-8hy5 (claude), 2026-12-20 22:41:07

# 1408521B0
Move constructor: 0x40-byte header + two flags copied, then a pool byte-vector (capacity word: bits 0-62 capacity,
bit 63 not-owned) moved, or copied when the source does not own its storage (TLSF memalign align 1 on
g_141D0B5E0 under the SRW lock at g_141D0B5E8, byte copy loop).
Matching forms: capacity as a whole word with explicit 0x7FFF.../0x8000... masks (a 63/1 bitfield adds an
and/or merge), copy loop `for (p = first; p != last; ++p, ++out) *out = *p` (gives the `sub r14, rbx` offset form).
Instructions now match one for one; only register choice differs (this in rdi vs rsi, rbp/rsi vs rdi/r14/r15 in the
copy branch: 303 vs 304 bytes). An out-of-line member move ctor gives the same allocation. Register allocation.
