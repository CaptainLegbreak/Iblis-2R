
## 2r-l38k (claude), 2026-12-28 05:27:34Z

2r-l38k, 2026-12-28. best.cpp has the whole shape (418 of 417 bytes). Settled: the parameter is a union of the point and its 64 bits (that
reserves [rsp+8]); the clamp is `int nX = low; if (!(v < low)) { nX = v; if (right < nX) nX = right; }` with the sums made first; the tail is an
inline MoveCursor that takes the union by value and reads x as the field and y as `(int)(nBits >> 32)`. Left: inside the clamp the original reads y
from the stack copy ([rsp+24]) after comparing the register, and it splits the size from 0x140060B60 into both halves before the two offsets,
then zeroes x and y. A place helper that is given plain ints lets the offsets sink into the if; one given a rectangle by value doesn't.
