
## 2r-5d28 (claude), 2026-12-19 23:10:02

Blends a float array toward/from two sources: calls the first member's virtual slot 5 (0x28) first, then for out = {pData, nCount} computes out[i] = out[i] * (to[i] - from[i]) + from[i]. Arguments: this, out span, from, from stride (bytes, unsigned), to, to stride. If both strides are 0 the 12 from values and the 12 deltas are hoisted; otherwise both pointers advance by their stride per 12-float block. A scalar tail then walks from and to by 4 bytes.

best.cpp has that logic but compiles to 673 bytes against 362. The main gap is the scalar tail: MSVC auto-vectorizes and unrolls it (overlap checks, 4-wide loop, 4x scalar unroll), while the original is a plain one-element loop; #pragma loop(no_vector) only brought it to 529. The vector loops also differ: the original folds the from/out loads into subps/mulps/addps memory operands and computes all three 16-byte lanes before storing, which neither _mm_load_ps nor __m128 dereferences reproduced (MSVC 19.28 emits movups for both). Probably a template/SIMD helper whose exact shape is unknown.
