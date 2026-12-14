
## 2r-8hy5 (claude), 2026-12-14 18:46:10

# 0x1406A5070
Same shape as 140188480 and 1406666D0 (released): hash lookup by id (+0x30) returning node +8 or the empty string g_1415F6C40, table from sub_1404D63E0. The original keeps the iterator increment null test and the redundant node tests after each bucket-skip loop; every hand-written form (iterator struct, explicit gotos-free loops) folds them away. LTCG late inlining (iterator null test family).
