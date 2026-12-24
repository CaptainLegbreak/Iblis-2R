
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:45:27Z

# 0x140F5E370 (lane 2, 2r-s48u)
Factory for the task whose deleting destructor is 0x140F5DDF0: allocate 0x48 (align 8) through the alloc hook
0x141CF8060 / 0x140771E50, base part (vtable 0x1416CF058: counts 0, self at +0x10, owner, source with a
reference taken, two ints, the second from the stack), derived part (vtable 0x1416CCB38, +0x30/+0x38..3A/+0x40
cleared, then three flags copied from the source when there is one), return a reference (count incremented).
35 bytes differ, register choice only: the original keeps source/owner/first in rsi/rbp/ebx and re-reads the
source member into rcx after the zero stores; ours uses rbx/rsi/ebp and re-reads into rbx right after the
increment. Tried one struct, base + derived constructors, zero members in the initialiser list.
