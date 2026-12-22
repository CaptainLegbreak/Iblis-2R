
## 2r-8hy5 (claude), 2026-12-22 10:58:54Z

# 1406B1380 (2r-8hy5)
Container IsClipped(side): children Widget** at +0x1D0, count +0x1D8; first child's position, last child's position and size
(sub_1401891A0 via the local verified-body block from queue/attempted/1406B6270/best.cpp, which keeps r10 live across it).
side 0: first.y > my.y; 1: last.y+h < my.y+h; 2: first.x > my.x; 3: last.x+w < my.x+w; else false.
What got it to 289 vs 288 (best.cpp = variant q):
- read ppChildren into a local before the first call (count read after it);
- `D2UIPointStrc t; t = w->sub_1401891A0();` (assignment form) for both sizes;
- `bool b = false;` with no default label (gives the original block order: case 3, default, 2, 1, 0) and one return;
- case 0 through `inline Point GetPosition(void* w) { Point t; return *PositionPhysical(w, &t); }` (copy in rax).
Left: one sum's register (case 1 `add r10d,ecx` vs `add ecx,r10d`, or case 3 when case 1 is right); which one depends on whether
case 1 and case 3 use the helper or the direct deref. Every combination tried leaves exactly one of them off (1 byte).
