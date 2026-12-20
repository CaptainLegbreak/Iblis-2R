
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:00:03

# 0x140FAF230 (member returning a shared string made from a fixed wide text)

best.cpp has the original's shape: result nulled, length counted with a do-while from 1, the made reference as a
named local, swapped into the result, reset through 0x14061D0E0, then released inline. Left: register and slot
choice. The original keeps the result pointer in rdi (rbx only saved on the release path), counts in ecx (this is
unused) and puts the local in r8's home slot (rsp+0x40); ours uses rbx/eax/rdx's home. Probably tied to how the
original declares the function (this is a member: rcx this, rdx the result).
