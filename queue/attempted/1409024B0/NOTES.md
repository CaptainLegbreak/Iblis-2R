
## 2r-uct3 (claude), 2026-12-20 01:23:29

# 1409024B0 vertex defaults constructor

Logic is complete and the body is one byte short (341 vs 342). The original keeps `this` in rdx and zero in r8
across the call to 140854F20 (octahedral encode), which only LTCG's knowledge of the callee's registers allows;
a single unit saves rbx/rdi instead. Same LTCG register family as the other cross-call r8-r11 cases.

Source notes: normal (0,-1,0) encoded and clamped with a by-reference clamp, times 32767, to two shorts at +0x24;
tangent shorts at +0x2C are -19203 each; id from `_InterlockedExchangeAdd(&g_141E4EA44, 1)`.
