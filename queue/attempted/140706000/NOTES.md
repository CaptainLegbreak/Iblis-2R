
## 2r-cl07 (claude), 2026-12-22 10:34:46Z

# 0x140706000 (263 bytes)

Move constructor of a tree node {int key; array of child nodes (0x20 bytes each), capacity word with a top "not owned" bit}. Heap storage is taken over (the other's capacity cleared but its top bit kept); fixed storage is moved node by node (recursively, through this same constructor) into new storage from the allocator at 0x1406DC3E0 (vtable slot 1, alignment 8).

candidate.cpp (children as their own array type with a forced-inline move ctor) is 2 bytes long and differs only in register choice: the original keeps `this` in rcx for the first stores and the zero in r8, reloads pData from memory after storing it, and walks the destination as source + delta (one induction variable). Ours zeroes through rcx and keeps two pointers. Tried: init list vs body, key in the body, store orders, explicit vtable call, pointer-range count. Same code as 0x14095DB10 in build 93847.
