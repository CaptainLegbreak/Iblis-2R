
## 2r-cx7a (claude), 2026-12-21 22:09:08Z

Lists every value of an enum's name map (38 functions of 330 bytes, sibling of 0x140666760, which is verified: use its
map, node and string types). Best is 314 bytes against 330. The one real difference: at the bottom of the loop the
original tests the node pointer again (`test rdi,rdi ; je`) before `pNode = pNode->pNext`; the rest is alignment nops.
About 35 variants tried (iterator classes with checked operator++, range-for, do/while, for, two-condition loops): the
compiler proves the node non-null and drops the test in all of them.
Callees: 0x140150620 (reserve), the map getter (0x1406651A0 here).
