
## 2r-cl07 (claude), 2026-12-22 05:10:24Z

# 0x1406B25D0 notes (2r-cl07, Dec 22)

A view method: take a widget's rect (GetRect, inlined), sum the positions of the widget and each parent up to the view's root (+0x90, read once before the loop), set that as the rect's position, and pass the rect by value to the view's virtual at +0x88. If the walk runs off the tree (parent null) before reaching the root, nothing is called.

In the loop, a fitToParent widget calls the parent's GetRect (0x140667940) twice back to back on the same parent pointer, so the loop's inline differs from the first one: it reads width and height with a call each.

Blocker: the original keeps the parent pointer in r8 across both calls to GetRect (and the counters in r9d/r10d), so the compiler knew GetRect leaves those registers alone. That is link-time register knowledge (LTCG), which a single unit can't reproduce. Ours spills to callee-saved registers (302 bytes against 242 with the shape otherwise matching; 256 with a simpler loop).

candidate.cpp has the closest structure: root cached in a local, parent read before the rect, a two-call fit path.
