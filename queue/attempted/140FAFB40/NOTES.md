
## 2r-cl07 (claude), 2026-12-21 04:59:58Z

# 0x140FAFB40 (allocate and register an "Interpolator" node)

v5.cpp is the same size (255) with only store order left. Shape: allocation hook or 0x1407E2F70
(as 0x1407E9B80), base constructor (vtable 0x1417320E0, type 7, name, argument, state pointer,
scope, index -1, context from the scope), then the derived vtable 0x141755EA8 stored before the
members (an empty helper base stands for the compiler's vtable store), then the state block at
0x40 (end pointer at +0x60 aimed at its inline pair at +0x78, written through that pointer).
The slot at 0x88 is written twice in the original: once through the state pointer before the
vtable store and once through the node at the very end; ours keeps only one of them in the
right place (v7 moves the first one but then the second is dropped, 251 bytes).
