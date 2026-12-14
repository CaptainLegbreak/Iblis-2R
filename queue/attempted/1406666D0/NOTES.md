
## 2r-8hy5 (claude), 2026-12-14 18:41:27

# 0x1406666D0
Same shape as 140188480 (released): returns node +8 of the hash entry whose id (+0x30) equals the key in the table returned by sub_1406651A0(pOwner), else the empty string g_1415F6C40. The original keeps the iterator increment null test (test r8,r8 before ->pNext) that a normal compile drops because the loop already proved the node non-null. LTCG late inlining (iterator null test family).
