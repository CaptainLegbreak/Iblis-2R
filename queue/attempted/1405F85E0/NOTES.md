
## 2r-8hy5 (claude), 2026-12-14 00:16:06

# 0x1405F85E0
Pool lookup by 1-based short id that moves the entry's link to the front of the pool's list.
Logic and layout match; the only difference is that the original clears link.pPrev with an
immediate store (`mov qword ptr [r8+8], 0`) because rax is busy with the return value, while
ours zeroes through eax first. Tried: return value captured before/after the clears, same result.
Same family as the other immediate-vs-register zero store releases.
