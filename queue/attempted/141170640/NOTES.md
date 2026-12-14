
## 2r-8hy5 (claude), 2026-12-14 15:55:38

# 141170640 mutable sub-message (has-bit 4)

Same code as 1410E8610 (released): child ctor stores immediate zeros (+8 first, then vtable 1417CC018, +0x10, +0x18) and the null path reuses rax. Body assignments, init list + body, init list + memset all miss by 6 to 9 bytes. LTCG late inlining.
