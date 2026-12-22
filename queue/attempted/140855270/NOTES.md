
## 2r-8hy5 (claude), 2026-12-22 07:30:32Z

# 140855270 — constructor: keep the owner, take room for the source's 24-byte elements and copy them in two parts

Best: 282 vs 276 (/home/claude/scripts/855270.py; candidate.cpp in work/).
- The source span is copied as a 16-byte unit first (movups/psrldq) when written as a local copy of the by-value span.
- Element counts are signed byte differences / 24 (imul 0x2AAA...AB, sar 2, sign fix), not pointer differences
  (those give the exact-division form).
- sub_1408C1CD0(&storage, &room, storage.pData, count) returns a {begin,end} room; std::copy of the first
  (end-begin) elements to begin, then the rest to end, through memcpy.
Remaining: the original keeps the 0x2AAA... constant in r15 (pushed) where ours uses rbp, and after the call loads
room.end into rcx / room.begin into r9 (ours r9/r10), reloading room.end after the first copy.
