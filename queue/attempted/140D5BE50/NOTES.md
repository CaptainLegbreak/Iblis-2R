
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:40:02

# 0x140D5BE50

Reads a cached int (0x1C in 0x140D5BE50, 0x2C in its twin 0x140D5C2C0) from the data behind a weak handle: false when the handle is empty or expired (counter at target+8, use count at +8, read as volatile) or has no data (+0x10); the cached value when the owner's vtable slot 0x1B0 says no; otherwise a fresh read (0x140D7FCF0 / 0x140D815E0) that refreshes the cache when it returns 0. candidate.cpp gets every instruction but the register choice: the original moves the handle to r8 and back to rdx for the virtual call and builds the expiry bool in dl; ours leaves the handle in rdx and uses r9b (3 bytes shorter). Tried: expiry as a handle method, a target method, a free check, if/return and ternary, IsValid negated, split early returns. Same register choice each time. See the open weak-reference note in MATCHING_LESSONS (Units.cpp 768).
