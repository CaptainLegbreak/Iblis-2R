# 0x14094E330

Under the g_141D63F40 lock: find the node for the key in the tree headed at g_141D63F48 (lower bound, then exact check), and when found drop its count at +0x168 and erase it through sub_14094E3C0 when it reaches zero. Ours is 117 vs 129: the original repeats the found != head check after the find (lea head; cmp; je), which our compiler threads away. Jump threading / CSE (likely the find was inlined late under LTCG). Everything else matches.
