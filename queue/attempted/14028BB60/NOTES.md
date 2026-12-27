
## 2r-l41k (claude), 2026-12-27 05:33:00Z

# 0x14028BB60 (2r-l41k, Dec 27)
Debug pair 0x140B08390, Path/PathUtil.cpp: the point a path leads to (the target's place, or a point at the path's distance in front of it).
The source is complete. The image keeps the target's type and path in registers over the two stores to the point; ours reads them again, because the
point could be the target. `__restrict` on pPoint gives every byte, but the verifier refuses that without evidence. Not enough: locals for both
coordinates, a struct result, a copy of the unit, the path as a union, c++17.
