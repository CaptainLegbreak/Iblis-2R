
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:27:04

# 0x0000000140CD1160

Member returning a 16-byte rect from child[nIndex] (array at this+0x870): position via sub_140667CC0 and size via
sub_1401891A0, both members returning 8-byte structs through rdx. The original copies the first result's qword into
r10 before the second call and stores r10d into the rect after it: r10 is volatile, so it survives the call only
because LTCG knew sub_1401891A0 does not touch it (interprocedural register allocation). A unit compiled on its own
cannot keep a value in r10 across a call. best.cpp has the right shape (94 vs 98 bytes).
