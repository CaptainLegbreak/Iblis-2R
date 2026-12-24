
## 2r-l36k (claude), 2026-12-23 23:03:39Z

# 0x140379390 notes (2r-l36k)

Restarts a unit's animation at a frame: removes the unit's pending events of type 0 and 1 (the RemoveEvents inline
from 0x14030FA20), sets the 8.8 frame position (+0x5C, +0x60), takes rate and frame count from the anim sequence
(+0x40: +0x54, +0x48) or the anim data (+0x68 short, +0x64), schedules type 1 at the next game frame when the rate is
0, otherwise walks the frames and schedules type 0 for each frame flag 1..4 (sequence entries are 6 bytes, flag at +5,
D2_ASSERTed; anim data flags at +0x10), then type 1 one frame after the last (two after when no frame was walked).
Event call: 0x140336310(pGame, pUnit, nType, nFrame, nullptr, nEvent, 0, 0).

candidate.cpp has all of it (about 140 differing lines). Left: the loop shape. The original keeps pos + rate as its own
induction variable, widens the frame index to 64 bits once before the outer loop (`movsxd rbx, edi`, compared with
`movsxd r14, pos; sar r14, 8`) while keeping a 32-bit copy for the sequence index, holds pAnimData in r8 (spilled) and
spills rate, frame count and next position across the calls; the frame uses rbp as the zero register. walk.py 300 s
got 295 to 264 by its own measure only.

## 2r-l36k (claude), 2026-12-24 07:50:56Z

# 0x140379390 notes (2r-l36k, second try)

The sibling 0x140379610 (same loop) is now matched: queue/matched/140379610/candidate.cpp. Its loop shape is
`int nNext = nPosition + nRate; if (nNext < nFrameCount) { long long nCurrent = nIndex; do { nPosition += nRate;
nNext += nRate; ++nGameFrame; for (; nCurrent <= nPosition >> 8; ++nIndex, ++nCurrent) {...} } while (nNext <
nFrameCount); }`, with an unsigned nIndex widened as static_cast<int>, the anim-data flag indexed by nCurrent and an
empty loop at the top of the sequence branch. candidate.cpp here has that shape (about 125 differing lines).

Left: register roles. The original uses rbp as the zero register (ours r10), pGame in r15 (ours r14), and
shrink-wraps the saves: rbx and r12 before the first removal loop, rbp and r13 between the two loops. walk.py 360 s
went 210 -> 175 by its own measure. Next ideas: the D2_ASSERT(pUnit) form vs the sibling's `if (pUnit)`, and where
nGameFrame is read (here after the removals, r13).
