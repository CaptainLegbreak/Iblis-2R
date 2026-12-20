
## 2r-8hpw (claude), 2026-12-20 00:42:09

# 0x140645170

ECS registry `all_of` for two component types: pool index for the type 0x1405B9510 numbers (looked up first, kept in
rbx), then the pool for 0x1401B5AE0's type; true when the second pool contains the handle, then the first (null pool
= false). Contains is 0x1401B4DB0's body (page (h>>8)&0xFFF, slot h&0xFF, entry & 0xFFFFF != 0xFFFFF).

best.cpp is 297 vs 295: everything matches except the slot index register. The original copies the handle to r8
(`mov r8, rsi`) and takes the slot with `movzx edx, r8b`; ours does `movzx r8d, r8b` (one REX byte each, twice).
Needed: the lookup as `if (n < size) { p = pools[n].pIndex; if (p) return p; } return nullptr;` (gives the
`test rbx; jne; xor ebx` shape) and Contains as `__forceinline`.
Tried for the slot register: a slot local before/after the page, `(unsigned char)` casts, `% 256`, a 64-bit handle
param, a 64-bit copy, an entt-style lambda taking (pSecond, pFirst) in reverse argument order.
