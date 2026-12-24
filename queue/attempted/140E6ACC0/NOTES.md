
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:35:21Z

# 0x140E6ACC0: factory, new 0x100-byte object (allocation hook 0x141CF8060 or 0x140771E50, align 8), vtable 0x1416C1478

candidate.cpp gives every store and the right size class (216 vs 215 bytes). Left:
- the two 12-byte slots at +0xC8: the original builds them at `(this+0xC8) & ~7` with a null check before each
  (`and rdx,-8; je`, `add rdx,0x10; je`), like placement new on a pointer the compiler can't prove non-null; ours
  drops both checks whatever form is used (placement new through void*, direct, value-initialised POD (213 bytes),
  a pointer loop (225 bytes));
- the original keeps the new object in rcx and zero in rax; ours object in rdx, zero in rcx.
