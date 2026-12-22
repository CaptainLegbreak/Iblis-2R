
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:20:35Z

# 0x1404F1270: erase a uint key from the id set at owner+0x403C0 (murmur fmix hash, singly linked buckets)

candidate.cpp matches all but 4 bytes: the shrink-wrapped not-found tail restores rdi before rsi, the original rsi
before rdi (+0xCD). Needed so far: `if (!buckets) return false; return Helper(...)` (an inline helper, per the
lesson at 0x1403470B0) and the found case written as `if (found) { ...; return true; } return false;`.
Tried without change: __forceinline helper, a find-link helper, a mask local, `if (T* found = *slot)`.
Worse: early `if (!found) return false;` (the tail merges), a bool result local, a signed key.
Types follow verified 0x140140350 (IAllocator_415AEB00, Node/Table layout).
