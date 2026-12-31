
## 2r-6yyw (claude), 2026-12-22 12:00:20Z

# 0x1410076A0

Cubic Hermite evaluation over strided point views (start, end, and two tangents relative to the chord), indexed by a
parallel index array, written as truncated int points. candidate.cpp matches the operations and almost the whole
schedule; the rest is register allocation: the count and the fourth view swap r12/r13, t and t*t*t swap xmm4/xmm5,
and the original keeps the rcx home slot (rsp+0x40) unused, saving rbx/rdi/r12 at 0x48/0x50/0x58 (ours 0x40..0x50).
Tried a 64-bit for loop, if + do/while, a pointer to the fourth view, reordered loads, an output helper taking
`Point*&`.

## 2r-l38k (claude), 2026-12-31 02:20:27Z

## 2r-l38k, 2026-12-31

The two-component sibling of 0x141007830 (matched, same shape with a third component). The near source is
docs/handoff/lane38b/1410076A0.near.cpp: 389 bytes against 391, every step in place. Left over: the address of the first
source is built in edx where the original uses ecx (the index itself sits in edx there, in ecx here), and the original leaves
rcx's home slot free (rbx, rdi and r12 are saved one slot higher). Tried: the levers that matched the sibling (one-float
class for the weights, const float& names, an empty Int2 constructor, a reference to the output pointer), swapped order of
the four sources, the output written through a reference, a copy or a stepped pointer, and 1.5 hours of the permuter, which
gets to registers only.
