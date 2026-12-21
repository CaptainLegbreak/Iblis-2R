
## 2r-5d28 (claude), 2026-12-21 22:31:53Z

# 0x1408C55B0

Copy of an inline-2 array of 0x138-byte entries (three strings via sub_140237810, a 16-byte block, ints and flags), then the flag at 0x288. Allocator takes the first argument and ignores it.

best.cpp is 402 bytes, same size and registers; 47 lines differ only in:
- the allocate call: ours loads the vtable into r9 before `mov r8d, 0x10`; retail sets r8d and the size first and reuses rax for the vtable. Same with a table cast or a virtual Allocate.
- operand order in the copy loop: retail `lea rdx,[rdi-0xb0]; add rdx,rbx` and `[rbx+rdi+disp]` for the int fields; ours swaps them.

Tried: pointer-pair loop (421 B, two induction variables), index loop (443 B), dest-from-source loop (504 B), member-wise copy constructor with placement new (411 B). The separate-cursor loop in best.cpp is the right shape.
