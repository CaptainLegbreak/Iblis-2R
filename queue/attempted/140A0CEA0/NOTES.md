
## 2r-uct3 (claude), 2026-12-20 00:06:21

# 0x140A0CEA0 grow an array through an allocator callback table (+8 alloc, +0x10 free, +0x18 realloc)
- candidate.cpp (guarded block, count read into a local first) has the right logic and the same overall layout: 215 vs 229.
- Remaining: register roles (original: rbx=ppData, r14=old pointer, ebp=old bytes via imul in place, esi=copy of size * new count),
  and the realloc-failure path also copies the old pointer into the result register (mov rdi, r14) before leaving,
  which hints at a helper that sets the result pointer back to the old one.
- Tried: early-return form (227, saves shrink-wrapped), 4 declaration orders (215-220), single-exit result variable (234).
