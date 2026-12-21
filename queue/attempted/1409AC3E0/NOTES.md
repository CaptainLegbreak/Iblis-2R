
## 2r-uct3 (claude), 2026-12-21 17:28:58Z

# 0x1409AC3E0 move constructor, array with four inline 16-byte entries

Best candidate: work/1409AC3E0/candidate.cpp (302 vs 304 bytes, same instruction
sequence apart from register choice and the copy loop's base register).

Findings:
- The capacity word must be a raw 64-bit value with explicit masks
  (top bit = storage not owned). With a 63/1 bit-field the owned branch computes
  0x8000000000000004 & mask at run time instead of storing the constant 4.
- The grow test compares against the constant 4 (`nCount > 4`), not the field.
- The output pointer is a local that starts at the inline buffer and becomes the
  allocation (not a reload of pData); this fixes the loop's out pointer (r8).
- Element is {int nKey; owning pointer} whose move clears the source pointer.

Remaining: register assignment. Original keeps this in rsi, the source data in
rdi, zero in rbp, count in r14, end in rbx; ours uses rdi/rbx/r14/rsi/rbp. The
original's copy loop also walks a pointer to the entry's second field
(rcx = &in->p, compare rcx-8 to end). Tried nested owner type with placement
new, helper member for the owned branch, init in body, store reorders: no
change. Register-assignment family.
