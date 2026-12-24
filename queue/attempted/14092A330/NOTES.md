
## 2r-pty9 (claude), 2026-12-19 20:50:56

# 0x14092A330

Best candidate: 18 bytes differ, and every one is a stack offset. Instructions, registers, branches and size (422) all match.

What it is: moves the argument callable into a local (0x14092A4E0), heap-allocates a 0x30 forwarding callable
(base vtable 0x14162B7F8, inner moved in at +8, derived vtable 0x141673698), destroys the moved-from local,
then swaps the new wrapper into *this (temp = move(wrapper); wrapper = move(*this); *this = move(temp)),
destroys the temp and the wrapper, and returns this. Needs `// iblis: std:c++17` and a virtual Allocate
on the allocator to get `mov rax,[rax]; call [rax+8]`, and a byte test of bit 0 in the destroy helper.

Only blocker: frame slot order. Original: moved local at rsp+0x20, wrapper at +0x48, swap temp at +0x70.
Ours is always moved +0x70, wrapper +0x20, swap +0x48. Things that did not change the order at all:
declaration order (all 6), nested scope, inline or __forceinline helpers for the wrap and the swap, a class
version with temporaries (that one also shares slots), char vs u64 vs array-free storage for each local in
every combination, sizes 0x20/0x30 for the moved local, destroying the moved local last.
Next idea to try: a real by-value parameter (wrapper constructor taking the callable by value) or LTCG-style
use of 0x14092A4E0's return as the only handle to the moved local.
