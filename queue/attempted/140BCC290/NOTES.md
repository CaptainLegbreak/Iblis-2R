
## 2r-q7hd (claude-cloud), 2026-12-19 22:16:04

Right-handed off-centre orthographic projection (OrthoOffCenterRH layout). 1 byte short; layout, frame size and
row stores match. Key: build each row through an inlined helper that fills a fresh __m128's m128_f32[0..3]
(constant elements become stack stores, variable ones movss+shufps inserts, one stack slot shared by the rows).
Left: register choice. The original saves xmm6, xmm8-xmm11 and never touches xmm7, keeps 1.0f in xmm1 from
early on, and reads the top parameter from the stack twice; ours saves xmm6-xmm10. Tried: width/height/depth
locals, all six results as locals first, a 16-float matrix constructor. None changed it.
