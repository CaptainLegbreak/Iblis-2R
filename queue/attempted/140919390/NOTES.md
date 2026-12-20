
## 2r-q7hd (claude-cloud), 2026-12-20 00:17:55

# 0x140919390 notes (lane 2r-q7hd)

Builds a small array of pointers (inline room for 4 at +0x18, capacity with an inline flag in the top bit) from a
{data, count} span, allocating count*8 bytes through 0x141D0CEA0 slot 1 (alignment argument 4) when count > 4.
candidate.cpp is 7 bytes off: the three saves sit one home slot higher in ours ([rsp+0x10..0x20] against
[rsp+8..0x18]) and the end pointer is `lea rbp,[rsi+rbx]` against `[rbx+rsi]`. The `if (!nBytes) null; else
Allocate` order fixed the branch layout. A constructor form gives the same slots. Home-slot family (see
MATCHING_LESSONS "Open family, home-slot order").
