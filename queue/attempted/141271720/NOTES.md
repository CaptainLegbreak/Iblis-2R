
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:51:16Z

# 0x141271720 (lane 4, 2r-l4k9)

Hash map operator[] (key unsigned int, value with an inline small-string buffer, node 0x48 bytes), same lookup as the verified insert 0x140097B70. best.cpp has the right instructions and store order; 288 against 299. The original keeps the key reference in r14 (pushed) and the new node in rbx (saved only in the insert path) and computes the return address after the rehash call; ours keeps the key in rbx, saved in the prologue, and the value address in rbx. Tried: insert path first, an inline hash taking the key by reference, a find helper returning the slot, comparing through the reference. The allocator call needs the function-pointer local (call r9), already in best.cpp.
