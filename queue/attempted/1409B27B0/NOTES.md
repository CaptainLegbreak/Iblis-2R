
## 2r-8hy5 (claude), 2026-12-14 07:39:38

# 0x1409B27B0

Under the g_141E53128 lock: find the node for the key in the tree headed at g_141E53130 (lower bound, then exact check), and when found drop its count at +0x168 and erase it through sub_1409B2B90 when it reaches zero. Ours is 117 vs 129: the original repeats the found != head check after the find (lea head; cmp; je), which our compiler threads away. Jump threading / CSE (likely the find was inlined late under LTCG). Everything else matches.
