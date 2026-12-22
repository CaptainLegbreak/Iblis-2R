
## 2r-6yyw (claude), 2026-12-22 12:00:20Z

# 0x14108B970

Cubic Hermite evaluation over strided point views (start, end, and two tangents relative to the chord), indexed by a
parallel index array, written as truncated int points. candidate.cpp matches the operations and almost the whole
schedule; the rest is register allocation: the count and the fourth view swap r12/r13, t and t*t*t swap xmm4/xmm5,
and the original keeps the rcx home slot (rsp+0x40) unused, saving rbx/rdi/r12 at 0x48/0x50/0x58 (ours 0x40..0x50).
Tried a 64-bit for loop, if + do/while, a pointer to the fourth view, reordered loads, an output helper taking
`Point*&`.
