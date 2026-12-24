
## 2r-l33k (claude), 2026-12-24 08:48:40Z

One register pair off (2r-l33k, 2026-12-24); tools/equiv.py: EQUIVALENT. The original has the owner in r8 and the height in r9d, ours the other
way round (13 bytes). Everything else is equal.

What settled the rest: the two rolls of the second limited roll are two differently written helpers (plain 64-bit in one branch, the union in the
other), which keeps the high-half store in each branch; the first roll stores its seed after the result (high half, _WriteBarrier, low half); the
version of a null missile is an int 0, which needs no instruction because rcx is already 0; the missile and owner id in one-member structs.
Registers came out right (with an extra stack copy) when the height was the z of a three-int offset copied as a whole.
Tried on the pair: holders for owner and height, int/unsigned/long long height, helper functions, memcpy, walk.py (340 rewrites).
