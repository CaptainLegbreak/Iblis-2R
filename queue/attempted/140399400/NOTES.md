
## 2r-lqct (claude-cloud), 2026-12-20 01:17:31

# 0x140399400

Move assignment of a 0x188-byte record: scalar members, a 16-element inline vector of 12-byte points at +0x40
(free own heap block; steal a heap block, or copy elements, allocating when they do not fit or the target is
on the heap), more scalars (+0x13C copied as one qword: an 8-byte pair), and a callback slot at +0x158
(Destroy + 0x14005F1C0 + 0x14008F8C0, as in 0x140982590). best.cpp is 711 bytes against 717.

Fixed so far: read pData into a local before the allocator call for Free; Assign reads the other vector's
begin/end after `nSize = 0`; the steal branch reads other.pData before `nCapacity &= mask`.
Left: register roles. The original keeps this in rsi and other in r14 (pushes rbx, rsi, r14) and computes
&other.tPoints (rdi) before &tPoints (r15); ours puts this/other in rdi/rsi and the vectors in r14/r15.
Tried a reference local, a free MoveAssign(dst, src) and a MoveFrom(pointer) member.
