
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:33:01

# 0x1410355B0

Best: best.cpp is 213 bytes with 7 bytes off, all at +0xAC. The original steps the output pointer (`add rax,0x10`) before it reloads the index stride (`mov ecx,[rsi+0xC]`); ours does the two the other way round.

What got the rest:
- The span comes from the owner as two scalar loads into a 16-byte aligned local, then copied to a second aligned local (that gives the movaps/movdqa round trip through [rsp]).
- The last index starts at the span's count.
- The quaternion is an `__m128`: `_mm_load_ps` of the default global, `_mm_loadu_ps` of the chosen entry, `_mm_storeu_ps` to the output.
- Computing the entry pointer first, then `nLast = nIdx`, then a pointer ternary gives the cmovb.

Tried without effect on the swap: ++p in the body, in the for header, with the stride step; do-while; index loop; float* output; typed source pointer; size_t stride cast; post-increment store.
