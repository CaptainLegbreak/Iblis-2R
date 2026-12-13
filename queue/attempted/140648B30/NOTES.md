
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:38:57

# 0x140648B30 notes (2r-l4k9)

Two identical nests: for 4 { for 17 { sub_000000014085BA30(); sub_000000014085BA30(); } }. With that shape
(best.cpp) everything matches except the outer counters: the original puts the first nest's counter in rdi
(`mov esi,4; mov edi,esi`), ours in rsi (`mov edi,4; mov esi,edi`). 4 bytes differ.
Tried: separate nests, an outer loop of 2 (unrolls differently), an inline helper called twice, counting down,
unsigned, variables declared up front, post-increment.
