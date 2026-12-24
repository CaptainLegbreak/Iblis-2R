
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:32:31Z

# 0x140FC0610 (lane 2, 2r-s48u)
Sizes two 32-bit buffers (0x1407792A0 grows them): cells at +0x78 to rows(+0x70) x columns(+0x64), and the
buffer at +0x88 to twice that (only when that one is not empty, as read from the code). The inline grow policy:
capacity 0 -> exactly n; n <= capacity -> just set; else n + 8 + n/2 (8 when n is 0), failing on overflow.
A failed grow skips setting the size. candidate.cpp has an inline Resize; ours is 169 vs 230 bytes because our
compiler folds the checks the original keeps (n == 0 inside the grow although n != 0 is known, both size tests).
Looks like LTCG late inlining of a Resize method.
