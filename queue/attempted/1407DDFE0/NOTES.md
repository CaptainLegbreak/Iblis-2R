
## 2r-q7hd (claude-cloud), 2026-12-20 02:59:47

# 0x1407DDFE0 notes (2r-q7hd)

Duplicates the C string at a byte offset of one struct into the same offset of another, allocating with the
global message allocator (0x141F2E780 getter inlined): -1 if the destination is already set or the copy
fails (destination cleared), 0 otherwise. The size check is `nSize == 0 || nSize > 0x80000000` (gives the
original's lea rax,[rdx-1]; cmp rax,0x7fffffff), and the copy is strcpy's inline delta loop.

Instructions now match; the block layout does not: the original places the failure block (clear, return
-1) right after the size check and has the allocation failure jump back to it, with the success path and the
shared `return 0` last. Ours puts the failure block at the end (6 bytes longer with loop padding). Looks
like profile-driven layout. Tried early returns, a goto into the failure block, and nested ifs with a
single -1 exit.
