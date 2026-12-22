
## 2r-6yyw (claude), 2026-12-22 18:57:20Z

# 0x1414E2F80 (2r-6yyw)

Under the SRW lock at this+0x68, clears two chained hash maps (the Clear() shape of
0x1413A5F10): this+0x70 with nodes {next, 0x80-byte key destroyed by 0x14133F6A0,
shared_ptr at +0x88} and this+0x90 with nodes {next, shared_ptr at +8}; nodes freed
through 0x140BB4BD0. Lock release is a tail jump.

candidate.cpp has the same instruction sequence with different registers and loop
alignment (429/405 because of nop padding and register choice). The original pushes
r12 and never uses it, keeps zero in r13, shrink-wraps r15 for the first map's index
and uses rbp as the second map's index, with node rdi / control block rbx; ours keeps
zero in r12, r15 as both indices, node rsi / control block rdi.
Tried: RAII guard over RTL_SRWLOCK*, explicit Acquire/Release calls, a Mutex class
with lock()/unlock() under a reference guard: all identical output.
