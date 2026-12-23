
## 2r-l22d (claude), 2026-12-23 23:56:03Z

Cost 12.7. Only the inlined mana getter differs: in the image its two early exits share `mov esi, eax` with eax = 0, the third writes `xor esi, esi` and jumps, and the value is stored to [rsp+50] afterwards. Everything before and after it is equal.
