
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:09:10Z

# 0x140EAB330 (lane 2, 2r-s48u, Dec 21)

Writes one 16-byte corner vector into every vertex of a quad list, four vertices per step (stream: data +0, count
+8, stride +0xC; 16 bytes when the stride is 0). Vector: x = flag+8 ? -1 : 1, y = (+0xA == +9) ? 1 : -1,
z = flag+8 ? 1 : 0, w = (+0xA == +9) ? 0 : 1. candidate.cpp gets the size, loop and stores right.

Left: the original computes the four floats in xmm registers (1.0 and -1.0 loaded once, selects with movaps/xorps
in the order y, x, w, z), stores them with movss and reloads with movups; ours stores immediates straight to the
stack (4 bytes larger, and rbx saved in a home slot instead of pushed). Tried: float locals, braced init,
an inline constructor, _mm_setr_ps (registers but shuffles instead of the stack round trip). Possibly the values
come through a small inline float helper the compiler cannot fold.
