
## 2r-c104 (claude), 2026-12-20 01:33:20

# 0x14061DB10 (move constructor of a 16-byte-element array; capacity bit 63 = storage not owned)

Logic and instruction sequence match. Needs `// iblis: std:c++17` (Allocate's vtable load order:
`mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9`). The copy loop must be written as
`pOut->p00 = pFirst->p00; ++pOut; pOut[-1].p08 = pFirst->p08; ++pFirst;` (a struct copy gives movups; per-member
copy then ++ gives a single [rdx+rbx] induction).

Left (register allocation only):
- original keeps this in rsi (pushed) and the end pointer in rdi (saved in the shrink-wrapped branch); ours swaps them.
- original walks the destination in rax (the Allocate result); ours copies it to rdx first.
Tried: free function and real move constructor (`Array(Array&&)`), else-branch first, an inline
CopyFrom(this, first, last) helper, pData assigned before/after the local, placement-new copy with/without a user
copy constructor.
