
## 2r-8hy5 (claude), 2026-12-14 01:48:10

# 0x14083B110 released

Uninitialized move of 0x18-byte entries: the two pointers move (the source is cleared) and the int and two bools copy. Then 0x1405B7050(end, end) runs, which is the empty backout destroy, and the function returns the end.
The best source (`new (pOut++) T(move(*pFirst))`) is 118 bytes vs 119, with the same order and early dest increment.
The original addresses the destination as source + (dest - source) through the `sub r9, rdx` delta. Ours keeps a copy of the old dest pointer in r9 instead. Member-init vs body-assignment ctors, a backout struct, and several loop shapes don't produce the delta form.
