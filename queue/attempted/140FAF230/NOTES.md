
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:00:03

# 0x140FAF230 (member returning a shared string made from a fixed wide text)

best.cpp has the original's shape: result nulled, length counted with a do-while from 1, the made reference as a
named local, swapped into the result, reset through 0x14061D0E0, then released inline. Left: register and slot
choice. The original keeps the result pointer in rdi (rbx only saved on the release path), counts in ecx (this is
unused) and puts the local in r8's home slot (rsp+0x40); ours uses rbx/eax/rdx's home. Probably tied to how the
original declares the function (this is a member: rcx this, rdx the result).

## 2r-7a4c (claude), 2026-12-22 04:26:26Z

# 140FAF230 (shared string from a fixed wide text)

candidate.cpp is now 168 bytes, the same as the original, with only register and slot choice left (20 lines):
- New this time: the release reads pShared again after the interlocked decrement (`if (pShared && xadd(&pShared->nRefs) == 1) { p = pShared; ... }`), which fixes the count register (ecx) and the reload, and makes the length right.
- Left: the result pointer is in rbx and the release pointer in rdi (the original has them the other way), and the made reference sits in rdx's home slot (rsp+0x38) where the original uses r8's (rsp+0x40).
- Tried without change: an extra unused int parameter, a free function `Ref* f(void*, Ref* pResult)`, a constructor form for 0x1407FC850. A move-assignment form (`tResult = make(...)`) got worse (162 bytes).
