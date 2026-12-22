
## 2r-6yyw (claude), 2026-12-22 19:34:59Z

# 0x1406BCFA0 notes

UI frame layout: refreshes active children (vtable +0x10), then shows or hides itself (vtable +0x50, the hide is a
tail call) by its first child's visibility; places that child at (left 0x90, top 0x88) and sets its own size to
padding + the child's scaled size clamped to [min, max] (width 0x98/0x9C, height 0xA0/0xA4).

candidate.cpp is 23 bytes off, same size. What it needed:
- the visible case first (`if (visible) {...} else SetShown(false);`), which puts the tail call at the end;
- the end of the children loop computed once;
- a clamp that tests the minimum first and returns a reference (std::clamp tests the maximum first);
- the bFitToParent flag read once and passed to an inline rect helper (the image calls GetRect twice under one
  test: LTCG knew GetRect leaves the child alone; `__declspec(noalias)` on GetRect doesn't do it);
- the position built in a point local with x, the child pointer, then y (gives the image's load order).
What remains: x is in ecx where the image has edx, and our compiler moves the `cmp [child+0x52]` above the two
position stores where the image keeps it right before its branch. Tried: setter members, the scale read before
the stores, assigning the point whole (worse).
