
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:51:16Z

# 0x141271720 (lane 4, 2r-l4k9)

Hash map operator[] (key unsigned int, value with an inline small-string buffer, node 0x48 bytes), same lookup as the verified insert 0x140097B70. best.cpp has the right instructions and store order; 288 against 299. The original keeps the key reference in r14 (pushed) and the new node in rbx (saved only in the insert path) and computes the return address after the rehash call; ours keeps the key in rbx, saved in the prologue, and the value address in rbx. Tried: insert path first, an inline hash taking the key by reference, a find helper returning the slot, comparing through the reference. The allocator call needs the function-pointer local (call r9), already in best.cpp.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:08:58Z

# 0x141271720 (lane 4, 2r-l4k9, second pass)

best.cpp is now 298 vs 299 and identical except that the key reference and the bucket pointer swap registers (original: key in r14, bucket in rsi; ours the other way, so one load is a byte shorter). What fixed the rest: an inline try_emplace that returns the node, insert branch first, return its value from the caller; the verified UIntHashTable_14008B260 table type; the value built by a constructor whose body stores capacity before the terminator. The same structure matched 0x140650E60 exactly. Tried for the swap: member or free helper, key by pointer, hash from the reference, result struct with bucket/end, key-before-next store order.
