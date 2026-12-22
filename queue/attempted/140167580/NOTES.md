
## 2r-m2zg (claude), 2026-12-22 18:26:40Z

# 0x140167580 (673 bytes): queue a callback to run 40 ms from now

Logic and every call are right (candidate.cpp): a blz::function by value, the lock at 0x141E128B8, the queue from
0x140167190, the time in nanoseconds plus 40000000, a make_shared<int>() (0x14016E820 inlined), then a lambda of
{callback copy by 0x1400781C0, time, shared number} in a blz::function pushed on the queue.

What is left is the null path of make_shared. The original keeps the block in rbx, tests it for null, and has neither
`xor ebx,ebx` on the null path nor a copy of the code behind it; the block + 0x10 is computed at the capture.
- `new (pAllocator, 16) Block()` with a noexcept operator new: our compiler runs the null path through a copy of the code
  behind it (665 bytes). A `_ReadWriteBarrier()` behind the construction stops that but leaves `jmp; xor ebx,ebx`, and
  r15 unused (657 bytes, 14 lines).
- `if (p) construct(p)` and the barrier: right but for `lea rdi,[rbx+10h]` hoisted into both arms, which moves the
  queue pointer to r15 (9 lines, candidate.cpp). Storing 0 through the member, through &nWeaks + 1, integer addition,
  `__builtin_launder` in C++17: the hoist stays.
