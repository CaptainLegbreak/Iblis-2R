
## 2r-cz7q (claude), 2026-12-20 02:17:59

# 0x14019B070 (Reserve of the global 20-byte-element array at 0x141E14978) — chat 2r-cz7q

best.cpp differs in 2 bytes: the capacity bitfield insert ends `xor rax,rcx; mov [g],rax` in ours and
`xor rcx,rax; mov [g],rcx` in the original. Everything else (the 0x1406E82D0 Reserve form with a function-pointer
Allocate and the old pointer read into a local before Free) is equal when the global is reached through a local
`Array* pArray = &g`.
Tried: direct `g.` accesses or an inline member Reserve() on the global (both 268 B), `cap + (cap >> 1)`, the old
capacity in a local (265 B).
