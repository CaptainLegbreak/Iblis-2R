
## 2r-pty9 (claude), 2026-12-20 00:11:12

Appends a pointer (ignoring null) to the global array at 0x141A455F0 (data, count, 63-bit capacity with a
not-owned top bit), growing by half when full. candidate.cpp is the same size as the original and every
instruction lines up except two spots:
- the growth test: the original has lea rax,[rdx+r8] (half + capacity); ours is [r8+rdx] whichever way the
  sum or the comparison is written;
- the allocator call: the original sets rcx, rdx, r8 and then reads the vtable into rax (mov rax,[rax];
  call [rax+8]); ours reads it into r9 before setting rcx. A helper that reads a C-style function pointer
  (exp variant) fixes the argument order but then calls through a register instead of memory.
