
## 2r-uct3 (claude), 2026-12-20 00:15:14

# 0x1410660D0 scale a strided array of float3 (packed float4 when stride is 16) by a vector
- candidate.cpp has the logic (aligned 4x unrolled loop, tail loop, float3 path with movlps + movhlps/movss) at 193 vs 245.
- The original saves xmm6-xmm8 around the unrolled loop without using them (leftover from an inlined vector helper);
  that unused callee-saved save family has not been reproduced. Unroll register use also differs.
