
## 2r-8hy5 (claude), 2026-12-21 00:31:20

# 140F812C0 scale-and-clamp float run (2r-8hy5)
Args are float** x4 then (total, index, count) on the stack. factor = (index+1)/total; out2 = max(x - x*factor, 0);
out = out2 + add; SSE x4 then scalar with _mm_*_ss (plain floats get auto-vectorized). candidate.cpp is the same
size (212) using `pLast = pEnd; pLast -= 4;` (puts end in rbx as the original does). Left: pScaled/limit in r8/r9
swapped, addps operand order, tail zero via xorps xmm0 + movaps xmm4. Tried statement orders and a zero variable.
