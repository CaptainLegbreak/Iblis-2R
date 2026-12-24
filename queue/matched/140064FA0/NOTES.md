# 0x140064FA0 (Resize of a vector of 0x40-byte protobuf messages) — chat 2r-cz7q

best.cpp is the same length as the original (510 B) with the same blocks: shrink = destroy the tail with 0x140065E40
and set the size; grow = if beyond capacity, new capacity max(cap + cap/2, n) stored first, allocate through a
function-pointer local from 0x140B3AC60's slot 1, copy-construct (vtable 0x14165C948, six zero words, MergeFrom
0x1406A9CF0, then copy the int at +0x38), destroy the old range, free it unless not-owned, clear the bit; then
default-construct the new tail (seven zero words; the fields must be named members: `aFields{}` gives SSE stores).
Left: (1) the shrink path loads pData twice (`add rsi,[rcx]`, `add rax,[rcx]`) where the original loads it once into
r8 — a pData local inside or before the branch, an Erase(begin()+n, end()) member and a const local all keep two loads;
(2) the copy loop's destination is biased +0x10 in ours, +0x14 in the original, and the original stores the first
zero field before the vtable. The same biased copy loop shows up in 0x14106A5B0/0x14106A310 (protobuf message vectors).
A class with a real compiler-made vptr instead of a stored pVtbl has not been tried.
