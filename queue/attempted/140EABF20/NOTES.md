
## 2r-9ydx (claude), 2026-12-22 07:49:38Z

# 140EABF20 (a + b on four floats) and its twin 140EAC420 (a - b): strided vector kernels, family of 140EACF50

- Scalar loop solved: `for (int j = 0; j < 4; ++j) ((float*)(pDst + i * nDstStride))[j] = ((const float*)(pA + i * nAStride))[j] + ...`
  gives the original's four scalar load/op/store groups (writing the four lines out is vectorised with alias checks, 800 bytes).
- Tail calls: with the scalar loop deleted, the bitwise-flag form (`bPackedA | bPackedB`, `bPackedA & bPackedB`) DOES tail-call the
  helper. With any scalar loop that is not vectorised, our compiler saves rbx/rbp/rsi in the home slots, makes a 0x20 frame and
  calls. The original pushes five registers and has no frame. So the tail-call loss is the same push-versus-home-slot prologue
  difference as elsewhere (tools/homeslot.py), not the flag form.
- Packed loop: the original counts down `((pEnd - 16 - pDst) >> 4) + 1`; every pointer loop tried keeps `cmp ptr, end; jbe`.
