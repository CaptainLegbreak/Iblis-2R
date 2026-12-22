
## 2r-7a4c (claude), 2026-12-22 05:34:56Z

# 1407ECE20 (trim the child array, prepare each child, remember the 0x19 and 0x1A children)

candidate.cpp is 2 bytes off. Two things got it there: the array is reached through a local `pChildren = &pOwner->tChildren` (this brings the original's unused r14 save), and the size is stored on both the equal-capacity path and the resize-success path (`if (n == cap || Resize(n)) nSize = n`).
Left: the two child loads are encoded `[rcx+rdi]` / `[rax+rdi]`, the original `[rdi+rcx]` / `[rdi+rax]` (offset register as base). Same family as 140EDE1C0. Tried without change: `i[p]`, a slot pointer `p + i`; an explicit byte offset added first changes the code (197 bytes).
