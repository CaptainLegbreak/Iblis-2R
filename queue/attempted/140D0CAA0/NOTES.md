
## 2r-7a4c (claude), 2026-12-22 06:47:41Z

# 0x140D0CAA0 (stop active items, release every entry of a tree and an extra one, halt the device)

candidate.cpp has every block in the image's order: the pointer-vector loop (+0x58/+0x60, `bActive` at +0x50, slot
0x38), the tree walk from the anchor at registry+0x18 (nodes: parent, left, right; value object at +0x28, slot 0x38
with 0), the extra entry at registry+0x58, then device slot 0xB0.
Left (280 vs 287): the image aligns the three loop heads with nops (profile-hot loops) and saves rbx/rbp/rsi at entry,
where ours shrink-wraps the saves and keeps the registry in rdi (image: rsi) and the anchor in rsi (image: rdi).
The LTCG build gives the same 280. Looks like PGO layout (loop alignment) more than source.
