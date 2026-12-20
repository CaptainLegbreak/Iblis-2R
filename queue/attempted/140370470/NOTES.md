
## 2r-cz7q (claude), 2026-12-20 13:30:12

Room placement test: D2_ASSERT(pRect); fail unless width/height >= 2, the position (compared as WORDs) is more than
2 tiles inside the rectangle and fits nSizeX/nSizeY before its far edge; then collision mask 0x3F11 at the point
(0x1402AB0A0) when size+2 <= 1 in both axes, else over the box {left = x - (w>>1), bottom = y - (h>>1), right =
left+w-1, top = bottom+h-1} (0x1402AB2B0; D2BoundingBoxStrc is {left, bottom, right, top}; give it the ctor the
verified 0x140126060 uses, or /GS adds a cookie). Returns !collision with `if (c) return 0; return 1;`.
Best (315 vs 313): position read into locals before the branch, y first. Remaining: register choice of x/y (orig y
in ecx, x in edx) and the order the box is computed (original: left/right first, stored to +0x20/+0x28, then
bottom/top).
