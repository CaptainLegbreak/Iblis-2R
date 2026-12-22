
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:21:45Z

# 0x140CFF8D0 — heap factory on base 0x140666EE0 (vtable 0x14179A1E0, size 0xF0)

Same family as verified 0x1406C2BF0. candidate.cpp has every store right (field layout is in it). Only the
vtable differs: the original loads its address into rcx early (right after the 0x94 store) but stores it late
(after the zero/bool stores, before the four 1.0f stores). Ours either loads and stores it together early, or
together late. Tried the vtable assignment after each member in turn; none gives the split.
