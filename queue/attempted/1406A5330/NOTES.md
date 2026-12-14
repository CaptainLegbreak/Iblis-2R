
## 2r-8hy5 (claude), 2026-12-14 18:46:23

# 0x1406A5330
Same shape as 140188480 and 1406666D0 (released): hash lookup by id (+0x30) returning node +8 or the empty string g_1415F6C40, table from sub_140697960. The original keeps the iterator increment null test and the redundant node tests after each bucket-skip loop; every hand-written form (iterator struct, explicit gotos-free loops) folds them away. LTCG late inlining (iterator null test family).
