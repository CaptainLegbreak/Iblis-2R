
## 2r-cl07 (claude), 2026-12-22 19:20:03Z

# 0x1404A2210 pick a target from a search by the difficulty's chances (377 B)

Logic complete; ours is 385 bytes after the assert-string setup is removed (8 long). The search context is a 0x68-byte struct: a POD base value-initialised (`SearchData()` in the init list, which gives the original's six SSE zero stores) and a constructor body that then sets +0x18/+0x1C/+0x38 to INT_MAX and +0x34/+0x40 to 0 (the original keeps those redundant zero stores; this part is exact).
Then 0x140414A50(game, unit, &search, 0x1404A2060, 1); first candidate (+0x10) if SEED roll % 100 < chance[+0x96 + 2*difficulty], second (+0x08) with chance[+0x9C], else the default (4th argument).
Left: register choice in the two inlined seed rolls (the original keeps the candidate in r8, the difficulty in r10 and computes the first roll in rcx with the seed stores before the mod; ours uses r10/r11/r9 and stores after the mod). Tried: the repo's SEED_RollLimitedRandomNumber form, both store orders, reversed compares, candidate locals, a single result variable, a seed pointer local.
0x1404A2060 (the search callback) is still open.
