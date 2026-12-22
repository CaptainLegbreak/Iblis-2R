
## 2r-7a4c (claude), 2026-12-22 19:01:07Z

# 0x140EA60C0 notes

Resolver method: copies its name-id slice (+0x40, the 16-byte movups copy, i.e. Slice_140984890::Assign), fails if
its value count (+0x80) differs from the slice count, then for each id looks up the name in the pool
g_141DE8030 (pages of 16-byte slots, id>>7 / id&0x7F; text inline at +0x20 or far when the length +0x10 is negative,
length & 0x3FFFFFFF), finds the name's index in g_141DE7250 with 0x1407E4540, and copies that 40-byte record's
24-byte value (+8) into the value array (+0x78); a missing name clears the result but keeps going.

best.cpp: needs the two global tables read into locals before the loop (the original keeps them in r14/r15 across
the calls). Left: frame 0x50 vs 0x40 (the original keeps the found index in this's home slot and reuses the slice
slot for the name view), a spare zero register, and the name view built in registers then stored at the join.
Callee 0x1407E4540 is still open.
