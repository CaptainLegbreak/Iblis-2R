
## 2r-7a4c (claude), 2026-12-22 09:34:03Z

# 141045270 lerp two points between from/to (t saturated with _mm_min_ss/_mm_max_ss), then min and max of them

best.cpp (candidate.cpp) has the arithmetic right (set_ss/max_ss/min_ss saturate, splat with shufps, sub/mul/add ps, 16-byte copies of the two results).
Blocker: LTCG inter-procedural register allocation. The original keeps both output pointers (stack args 5 and 6) in r9/r10 and the from vector in xmm4 across the calls to 140F5CB70/140F5CBC0, because the link knew those leaf callees leave them alone. Our unit must keep them in rbx/rdi/xmm7, which adds pushes and an xmm7 save (228 vs 209 bytes).
