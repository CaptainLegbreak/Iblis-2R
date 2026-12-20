
## 2r-cz7q (claude), 2026-12-20 10:47:55

# 0x14006A5D0 (Resize of a vector of 0x40-byte protobuf messages) — chat 2r-cz7q

best.cpp is the same length as the original (510 B) with the same blocks: shrink = destroy the tail with 0x14006B660
and set the size; grow = if beyond capacity, new capacity max(cap + cap/2, n) stored first, allocate through a
function-pointer local from 0x140BB4BD0's slot 1, copy-construct (vtable 0x141749538, six zero words, MergeFrom
0x1407199F0, then copy the int at +0x38), destroy the old range, free it unless not-owned, clear the bit; then
default-construct the new tail (seven zero words; the fields must be named members: `aFields{}` gives SSE stores).
Left: (1) the shrink path loads pData twice (`add rsi,[rcx]`, `add rax,[rcx]`) where the original loads it once into
r8 — a pData local inside or before the branch, an Erase(begin()+n, end()) member and a const local all keep two loads;
(2) the copy loop's destination is biased +0x10 in ours, +0x14 in the original, and the original stores the first
zero field before the vtable. The same biased copy loop shows up in 0x1410EE890/0x1410EE5F0 (protobuf message vectors).
A class with a real compiler-made vptr instead of a stored pVtbl has not been tried.
