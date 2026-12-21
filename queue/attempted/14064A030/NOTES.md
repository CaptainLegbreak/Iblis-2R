
## 2r-uct3 (claude), 2026-12-21 12:30:16Z

# 0x14064A030 main light to the renderer (direction + side vector, colour, two values)

Best: candidate.cpp, same length (303), only float register assignment differs.

- Direction = (F2C, F30, F34) times 1 / sqrt(dot); write the root as `_mm_sqrt_ss` (sqrtf adds the errno path).
- Side = cross(direction, (1, 0, 0)) with the zero products kept (no fast-math folding): ny*0 - nz*0, nz - nx*0,
  nx*0 - ny. Then vtable +0x388 (dir, side), +0x348 (F20, F24, F28), +0x168 (F40), tail +0x170 (F44), the renderer
  pointer g_141E28F00 reloaded before each call.
- Left: the original loads F30 into xmm5 and F34 into xmm3 and scales x, y, z in order; ours swaps y and z's
  registers and scales z first, so the zero products and the stack argument stores come out in another order.
  Tried: helper Cross with three component orders, a braced initialiser, x*inv against inv*x, in-place scaling,
  plain locals, Normalized/Dot/operator* helpers (longer), a settings struct over g_141E28F20 (worse).
- g_141E28F20 is declared char[] in 0x140038520; separate floats need a differs line.
