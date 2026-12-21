
## 2r-cl07 (claude), 2026-12-21 04:44:35Z

# 0x140ED13B0 (lengths of 4-float vectors)

Hand-written SSE: when both strides are 16/4 and there are at least four, it loads four vectors,
squares them, transposes with punpckl/hdq + movlhps/movhlps, adds, sqrtps and stores four lengths
at a time; the rest go through a scalar loop (0 + x*x + y*y + z*z + w*w, sqrtss). candidate.cpp is
only a scalar sketch; needs the intrinsics version.
