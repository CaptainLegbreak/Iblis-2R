
## 2r-8hy5 (claude), 2026-12-14 18:34:04

# 0x1402288A0
Looks up "PlayerInventoryExpansionLayout" and "PlayerInventoryOriginalLayout" widgets on g_141EF6910 and returns true if sub_140228930 accepts the original, the expansion, or the passed widget. Structure matches; the original drops sub_140228930 first argument (LTCG, no xor ecx) and shrink-wraps rbx restore before the first test with rbx/rdi swapped. ltcg_dropped_args plus register allocation.
