
## 2r-38pl (claude-cloud), 2026-12-14 15:23:36

# 14082E040 lessons
- Sibling of matched 14082DFB0 (same holder layout and calls); only extra is a byte store of 1 into the small buffer at +8 after it is zeroed (union {void* pObject; bool bValue;}).
- DIFF 12: original stores the qword 0 at +8 before the lea of the manager address; ours hoists the lea first. Tried store reorders, a helper for the clear, a cast store, unsigned char, pointer alias: all DIFF 12 (one reorder DIFF 18).
- Next idea: a C++ class with a constructor or member-init list for the storage, or the storage as a nested struct with its own inline ctor.
