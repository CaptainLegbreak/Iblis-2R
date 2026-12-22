
## 2r-8hy5 (claude), 2026-12-22 10:44:32Z

# 140EBDFB0 (2r-8hy5)
Strided e-to-the-power over floats: (pOut, nOutStride bytes, pIn, nInStride bytes, nCount). Stride 4 tail-calls sub_140ED3410(pOut, pIn,
nCount). Else for each element: x = load_ss(pIn) mul_ss the log2(e) vector g_1416CE760, splat, then the Exp2 helper from
queue/attempted/140ED3410/best.cpp with two changes that matter here: the three range shuffles (0x55, 0xAA, 0x00) are named locals
computed before the clamp, and the -1.0 mask is the image's g_141825AF0 read into a local before the loop (the original keeps it in
xmm6 and saves xmm6 only after the `pOut < pEnd` test, so: `if (pOut >= pEnd) return;` then the local, then a do/while).
best.cpp is that source. Left: the original loads the count stack argument into r8d once at the top (before `cmp edx,4`, which is
why it copies edx/r8 to r10/r11); ours loads it in each branch (imul from memory). Tried: a count local, swapped multiply operands,
if/else in place of the early return, computing the byte span before the test. Everything after that matches.
