
## 2r-uct3 (claude), 2026-12-20 00:04:40

# 0x140BA0B10 unsigned 64-bit parse (skip spaces via table 0x1416A8950 bit 8, '-' -> 2, strtoll-style call, ERANGE -> 1)
- candidate.cpp has the whole logic; body and call order are exact. 204 vs 228 bytes.
- Remaining: the original pushes rsi/rdi/r14 (we home-save them), keeps the end pointer in the 4th parameter's home slot,
  and gives every return its own copy of the epilogue (we share one). Tried an inline IsSpace helper and a break-style loop; same.
- Note: verified 0x141582184 is declared returning long, but this caller stores its full 64-bit result; the candidate
  declares it long long, so consistency would also need that declaration settled.
