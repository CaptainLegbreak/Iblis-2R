
## 2r-uct3 (claude), 2026-12-21 17:31:39Z

# 0x1410CEFA0 polygon clip against a horizontal line (one Sutherland-Hodgman edge)

Best candidate: work/1410CEFA0/candidate.cpp (285 vs 304; the for-loop form with an
early return was 301). Twin of 0x1410CEE60 (same shape, likely the x axis).

Shape that helps:
- Point list = {uint count; raw storage at +4}, data pointer computed as
  (addr(storage) + 3) & ~3 (the original's lea +7 / and ~3).
- Pushes are placement new WITH a null check: the standard <new> placement form
  drops the check, so use a tagged noexcept placement operator new.
- The current point is pushed by copy (one movsd), the intersection by (x, fValue).
- Prev index swap at loop top: `nLast = nPrev; nPrev = i;`.
- Intersection: (fValue - prev.y) / (cur.y - prev.y) * (cur.x - prev.x) + prev.x.

Remaining: the original moves pOut to r8 and keeps the output data pointer in rbx
across both pushes of the intersection path, with a tail-duplicated block for the
prev-inside path (test al; jne far; far: test dl; je intersect; push cur). Tried
xor/!=, nested if/else, ternary, explicit data local, do-while: none gives that
layout. Inside/outside test is (p.y - fValue) * fSide >= 0 via comiss/setae.
