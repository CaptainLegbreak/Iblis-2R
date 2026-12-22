
## 2r-7a4c (claude), 2026-12-22 07:27:01Z

# 14016B530 — item body-slot request check (looks up a record, then calls 140286420 with an out value)

Status: logic and branch layout match (candidate.cpp, 313 vs 298 bytes).

What's left: the out value passed twice to 140286420 (r9 and the 5th argument, both &local).
The original keeps it at [rsp+0x30] in a 0x40 frame with pushes and no /GS cookie. Ours:
- a 16-byte local (2 x long long, 4 ints, 4 floats, 2 pointers, 3 ints, align(16)) adds a /GS cookie;
- an 8-byte local goes to the home area and the prologue switches to mov-saves.
Also small: `xor cl,cl` vs the original `xor ecx,ecx` for the record-version argument, and cl vs al
for the body location byte.

Next idea: find 140286420's real out type (it's open); a type /GS doesn't count as a buffer might keep
the 16-byte frame slot without the cookie.
