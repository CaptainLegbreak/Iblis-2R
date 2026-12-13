
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:08:43

# 0x140290410 (lane 2r-djd1)
Body-location slot 4 (type 5) or 5 (other types) from the inventory grid (0x140285100 with g_141995918).
candidate.cpp has every instruction of the original, only the shared `return nullptr` block sits at the end in ours
and inside the else branch (right after its `test rcx,rcx`) in the original. if/else, inverted test, ternary, switch,
forceinline and positive nested ifs in the helper all keep our order. Looks like profile-guided block placement.
