
## 2r-8hy5 (claude), 2026-12-22 08:43:22Z

# 1406E4B10: remove expired listeners and the given one from a weak listener array at owner+0x130

Best: 210 vs 226 bytes; logic and branch layout match (work/1406E4B10/candidate.cpp).
- Array is {WeakEntry* data; u64 size}, entry {obj, rep} 16 bytes. Lock reloads rep->nUses each retry
  (do { n = volatile load; if (!n) fail; } while (CAS != n)). Release is uses -1 == 1 -> vfunc +0x10,
  weaks -1 == 1 -> vfunc +0x18. Erase is sub_1406E7FE0(array, entry) returning the next entry.
- Writing the test as `if (!obj || obj == target) erase; else ++entry;` gives the original block order.

Still different (home-slot family):
1. The original saves rbx/rbp/rsi in [entry+0x10]/[0x18]/[0x20], leaving rcx's home free; ours starts at 0x8.
2. The original loads size [rcx+0x138] first, then lea rsi / load data; ours loads size later.
3. Alignment nops follow from 1. An inline helper, an erase-if with a capturing lambda: no change.
