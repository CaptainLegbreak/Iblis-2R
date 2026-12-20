
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:46:17

# 0x141349D80 (blz chained_hash_table<u64>::find -> iterator)

candidate.cpp differs only in register choice: the original keeps the bucket array in r9 and this in r10 (mov r9,[rcx+8]; mov r10,rcx); ours keeps buckets in r10 and this in r9. 28 bytes differ, same length.

What is settled: the iterator {node +0, bucket +8, bucket end +0x10} is filled end first, then bucket (assignments in the ctor body in that order give the original store order on both paths); the bucket is `buckets + (found ? index : count)` (cmovne), not a separate end() return. Hash is murmur3 fmix64 of the key, node key at +0x10.

Tried without effect on the swap: a local copy of the bucket pointer, if(buckets){...} return end(), a while loop with explicit re-read, a local copy of the key.
