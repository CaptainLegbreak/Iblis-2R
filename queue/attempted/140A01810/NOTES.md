
## 2r-uct3 (claude), 2026-12-22 03:29:44Z

# 0x140A01810 — add 16-bit coordinate pairs as edges to two x-sorted edge lists

Best source: candidate.cpp (same length; 29 bytes differ, register assignment only).

- Args: owner (unused), bool all-to-second, unsigned point count, const short* points, list A, list B
  (each list: int count at +0, 32-byte entries {x, delta, 24 bytes} from +4).
- First pair (or every pair with the flag) goes to list B with x = p[1], delta = p[0]-p[1]; others to list A.
  Equal x only widens delta (min if negative, max otherwise); smaller x shifts the tail up one entry.
- The shift loop matches with a decrementing destination pointer (`*pDest-- = pEdge[nLeft]`), and the list pointer
  must be chosen in the branches with `aEdges` taken after them.
- Remaining: x and delta land in r9/r10 instead of r8/r9. Tried declaration order, statement order, int/unsigned
  counts, while loop, bool flag set in both branches, unsigned char flag, local copy of the points pointer — no change.
- Family: register assignment. Same code as 93847's 0x14106E810, if that one ever matched.
