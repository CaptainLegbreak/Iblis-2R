
## 2r-pty9 (claude), 2026-12-21 12:36:19Z

Pool allocator: pops an element off the free list, carving a new block into linked elements when it is empty.
Logic is right and every instruction lines up; same length. What is left is register allocation in the grow step:
retail keeps the new capacity in esi and the byte count / new array in edi (ours swaps them), loads the old
capacity into edx, hoists `mov eax, 8` above the shift, and sets rcx before rdx for the virtual Allocate call.
Tried: reading capacity into a local, a separate byte-count variable, ternary clamp, a function-pointer alloc
(worse), a named allocator local. The alloc/free helpers must be __forceinline.
