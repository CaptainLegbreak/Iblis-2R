
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:58:42

# 0x14099FF30 (lane 4)

Grows a global array's capacity word (g_141E527B8: 63-bit count, top bit = storage not owned) by half, at least to
the requested count (rdx), keeps the top bit, then allocates count * 0x150 bytes, align 16, through the global
allocator object at g_141D0CEA0 (slot 1, tail jump). Returns null when the size is zero. rcx is unused.

best.cpp (bitfield form) has the same instructions as the original; what's left is the register choice: the
original loads the old word into rcx and copies it to rax for the merge, ours keeps it in rax, and the imul
lands before the merge instead of after. Tried: masks by hand, a bitfield, a local copy of the word, ternary max,
add order, size computed inline, an integer first parameter. Looks like the register-permutation park in the lessons.
