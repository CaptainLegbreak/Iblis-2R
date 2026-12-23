
## 2r-l26c (claude), 2026-12-23 14:36:51Z

## 2r-l26c, 2026-12-23
Bone Wall on the shared front of the summon skills (0x1403B4DD0 and its callees with their bodies). Equal: the D2SummonArgStrc stores, the owner data (a
flag helper that clears, then sets: `n &= ~nFlag; if (bSet) n |= nFlag;`, both calls before the owner fields). Left, all in the missile part: the image reads
nSrvMissileA a second time after the D2MissileStrc is cleared (ours keeps the first value), keeps the wall length only on the stack, and holds the constant 1 in
r15d for the cmove and the return. That swaps nSkill and the record (r15, r12) and three stack slots in the whole function. No recorded function
reads a record field twice across such a clear. Tried: 11 ways to clear the struct, the part as an inlined function, by value, by pointer, by reference.
The unused argument 3 of 0x1403B6880 as 0 also needs lane26-standin.
