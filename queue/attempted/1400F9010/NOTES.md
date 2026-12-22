
## 2r-5d28 (claude), 2026-12-22 03:47:43Z

# 0x1400F9010 notes

Hash-map emplace on a uint64 key with a moved-in owning pointer (destroyed by 0x1400F8AF0): builds the 0x18 node
first, takes the pointer (source nulled before the node store, as a release()), hashes node->key with fmix64, frees
the new node if the key exists, otherwise links it and grows the table. Same shape as 0x14008ADD0.

best.cpp is the same size and the instructions match one for one; only registers differ. Retail keeps the shared
zero in r8, loads node->key into rdx after the value store, and walks the chain with rcx; ours puts the zero in r10,
loads the key into r8 before the value store, and walks with rdx.

Tried with no change: hash by reference, no key local, while-loop lookup, plain field stores instead of a Node
constructor, C++17, a move-only owner struct for the value, the value typed as unsigned long long.
