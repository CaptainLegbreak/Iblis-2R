
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:16:04

# 0x140A17470 (lane 2, 2r-s48u)

Pool::FreeBlock(block): unlinks the block from the live list (first +0x48, current +0x50, prev/next +0x08/+0x10),
subtracts its used size (+0x20) from the pool total (+0x88), releases its memory through virtual slot 2 (memory +0x38,
size +0x18), appends the block to the free list (head +0x58, tail +0x60) and subtracts 0x40 from +0xA0.

candidate.cpp (free list as a sub-struct with an inline PushBack) is 7 bytes off. The original stores the new tail
before reading the head (`mov [rbx+0x60], rdi; cmp qword ptr [rbx+0x58], 0`); ours reads the head first. With the
free list as plain members, MSVC also hoists the `add [rbx+0xA0], -0x40` above the push (22 bytes off). Tried: head
check before or after the tail store, else-branch form, `pHead = pTail`.
