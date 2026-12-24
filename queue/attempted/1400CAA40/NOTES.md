
## 2r-l31k (claude), 2026-12-24 02:51:19Z

0x1400CAA40 (move a unit to a tile when it is more than one away): candidate.cpp is filed as equivalent; the only
difference is that the original keeps nX in ebp and nY in r14d, ours the other way round. Things that mattered: the
monster check as `bCanMove = pMonStats ? flags & 4 : 0` (gives movzx/and and the 0x80 frame), the unit-type switch
for the event setup, the path-entry write indexed straight off the info pointer. Tried for the registers: storing
nY first, copies of the parameters, the distances in locals, abs(), asmclimb 240 s.
