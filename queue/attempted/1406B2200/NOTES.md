
## 2r-8hy5 (claude), 2026-12-22 08:36:14Z

# 1406B2200 — set a scroll offset along one axis from a 0..1 position

Best: 287 vs 281 (scripts: 6b2200.py; GetRect is the static noinline copy of 140667940 as in matched 1406B2890).
Logic matches: content size = child->sub_140667990().size; view = inherit ? parent's rect size : own rect;
horizontal: child->scroll.x = overflow > 0 ? -(int)roundf(overflow * pos) : 0; vertical: same for y, else
bAlignEnd (0xC8) ? view.y - content.y : 0 (the vertical branch re-reads child after roundf).
Remaining: the image keeps the float position in xmm3 across sub_140667990, GetRect and roundf (LTCG knew they
leave xmm3 alone); ours saves it in xmm6, and the content-size copy differs. Needs a static copy of 140667990 too,
and roundf's register use cannot be declared.
