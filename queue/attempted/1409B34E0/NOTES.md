
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:54:59

# 0x1409B34E0 (lane 2, 2r-s48u)

SmallArray<void*, 16>(const Range&): starts on the inline buffer (+0x18, capacity 0x8000000000000010 = inline flag | 16),
takes the range size from end - begin, allocates n*8 (align 8) from sub_140BB4BD0()'s allocator slot 1 when n > 16
(capacity = n & 0x7FFF...), copies the pointers and sets the count. Same family as matched 0x14061DC10.

candidate.cpp (copy loop in an inline helper) gives the original's loop shape (`sub r8, rbx; mov [r8+rbx], rax`), but:
- MSVC pads the loop head to 16 bytes with nops; the original has no padding there (possibly PGO).
- The allocator call loads the vtable into r9 (`call [r9+8]`); the original does `mov rcx, rax` first, then
  `mov rax, [rax]; call [rax+8]`.
Written inline (no helper), the loop becomes the pointer-increment form instead (191 bytes).
