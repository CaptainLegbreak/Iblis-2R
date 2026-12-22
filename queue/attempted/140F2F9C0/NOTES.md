
## 2r-cl07 (claude), 2026-12-22 18:12:43Z

# 0x140F2F9C0

Result: ours 389 bytes vs 383; the loop body matches except one register pick, the rest is the frame (the image pushes rbx/rbp/rdi/r13, spills the ref stride to [rsp] and saves rsi/r12/r14/r15 in home slots).
Particle quad UVs: args (layout, out span of __m128, span of {u16 stream, u16 index} refs, span of float streams, {frames*, count}). The table 0x1416CEFE0 (16-byte rows of unsigned corner indices) is picked by layout+8 + (layout+0xA ^ layout+9) * 2; rows' [0] and [3] are read after the empty check. For each ref: sample = streams[stream].data[index] (strided), frame = clamped (nLast < n ? nLast : n) integer of the sample made finite (inf mask at 0x142068548, non-const .data) and made positive (shift left/right 1); v = {b.x-a.x, b.y-a.y, a.x, a.y} for corners a,b of the 32-byte frame, built lane by lane through m128_f32 (gives the image's shufps/movss chain; _mm_set_ps gives unpcklps); the same v goes to four strided outputs.
Open: inf mask is loaded into xmm0 and copied (image loads it straight into xmm1); nLast lives in r11 not ebx; frame layout. Tried: mask forms (helper, set_ss, local, inline load), float by value, four declaration orders.
