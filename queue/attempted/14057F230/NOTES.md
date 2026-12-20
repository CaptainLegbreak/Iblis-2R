
## 2r-8hpw (claude), 2026-12-20 00:54:25

# 0x14057F230

Moves one array of 0xC0-byte entries (data, size, capacity:63 + flag bit) into another: steals the storage when the
source's flag is clear, otherwise sets size 0, allocates n * 0xC0 (alignment 16, through the slot read into a
register as in 0x14057BEF0) when n > capacity or our flag is clear, and move-constructs each entry with
0x1405B7340. The original keeps the destination pointer in rcx across that call (LTCG register knowledge), which
candidate.cpp reproduces by defining 0x1405B7340 (verified source) noinline in an anonymous namespace; its body
compares equal at its address.

Left: 14 bytes, only rsi/rdi swapped (original: rsi = pThis, rdi = end pointer; ours the other way round).
Tried: loading pOther->pData before clearing the flag (fixed the steal path order), loop increment order (fixed),
a pSource/while loop, a pThis copy, an inline Assign helper (free and member), swapping the if/else (breaks block
order), dropping noinline (inlines the ctor).
