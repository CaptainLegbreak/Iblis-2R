
## 2r-8hpw (claude), 2026-12-21 17:33:30Z

# 0x1407FE260: pins a thread to a processor set

What it does: with GetActiveProcessorCount and SetThreadGroupAffinity loaded, it uses the group API. Otherwise it
uses SetThreadAffinityMask and, for a single processor, SetThreadIdealProcessor. On success it calls SwitchToThread.
The import names are my reading of the call sites.

best.cpp is within a few bytes. What gets everything else right:
- The range {first, last} is copied as one 4-byte struct before the branch, and each branch reads first/last from
  that copy. This gives the dword load plus `movzx/shr` inside each branch.
- The two function-pointer globals are called through inline wrappers that read the pointer into a local first.
  This gives `mov rax, [g]; call rax`.
- The bit array keeps its words inline at `(this + 0xB) & ~3` (relative to +0x08), or on the heap when nWords < 0.

What remains: the original zeroes the GROUP_AFFINITY with xorps/movups and then reads Group back from the xmm
(`pextrw ecx, xmm0, 4`), storing it again with `mov [rsp+0x28], cx`. Ours folds the first group to `xor ecx, ecx`.
Tried `= {}`, memset, value-init `T()` and `{ 0, 0 }` (worse), and a for(;;) form of the group loop.
