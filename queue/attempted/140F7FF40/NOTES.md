
## 2r-pty9 (claude), 2026-12-19 22:25:10

# Node creator (kind 0x8000000F, second table 0x141755E98): same size, store order differs

Adapted from the matched sibling 0x140F5C390. candidate.cpp is 272 bytes like the original with the same stores;
only their order differs. The original stores the node's root (0x38) late, after the body's 0x48 field, the second
table pointer and the body's inline two-pointer storage (`lea rax,[rdx+0x80]; mov [rdx+0x60],rax; mov [rax],0;
mov [rax+8],0`), and stores body+0x48 before the second table pointer. Ours stores the root at the branch join.
Clearing the storage through its pointer was needed for the `[rax+8]` form; the base fields go in the order
kind, source, body, context, index, name. Tried without success: the root after the second table (that drops the
first table store, 262), body+0x48 written before the second table, the root passed into the body init.
