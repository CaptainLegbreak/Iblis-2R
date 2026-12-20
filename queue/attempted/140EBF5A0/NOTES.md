
## 2r-8hy5 (claude), 2026-12-20 23:25:18

# 140EBF5A0
Strided sign(x) = x * rsqrt(x*x) over floats (dst, dst stride, src, src stride, count), using the same RSqrt helper
as 0x140ED5EC0 (rsqrtss + one Newton step masked for 0 and inf). Loop body matches instruction for instruction
except register choice: the original computes x*x in xmm1 and compares the copy in xmm0 against zero and xmm1
against inf, then stores x*r from xmm4; ours swaps those registers, and the prologue schedules the inf constant
(mov eax, 0x7F800000 / movd / spill / reload) earlier. Tried swapping the mask operands, the final multiply order,
and the helper written inline in the loop with __m128 throughout; the allocation stays.
