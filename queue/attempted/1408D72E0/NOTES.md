
## 2r-l34k (claude), 2026-12-25 01:46:53Z

Every step of the original is there and in its order (1,535 bytes, 382 against 378 instructions; with registers and stack offsets masked 73
lines differ). It cuts a sorted batch into slices along the view's direction and adds one draw call for each.

What settled the body:
- The two vector helpers are loops over three components (`for (i < 3) r.a[i] = a[i] - t.a[i]`, a sum that starts at 0.0f), not x, y, z: with
  written-out components the compiler folds the view's address into each access.
- Square roots are `_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f)))`, the key test is `_mm_castsi128_ps(_mm_cvtsi32_si128(~key))`.
- `nQuads` and `nPerParticle` are locals; the three views are plain 12-byte copies ({data, count}) made before the 4-or-6 choice. The first 0x9c
  bytes are equal but for registers.
- The slice number starts at 1 and the loop tests `nSlice - 1 < nSlices`; the loop stands inside `if (nParticles)`.
- 0x140E56AB0 and 0x140E56940 are matched now (2r-l34k) and their bodies stand in the unit in an anonymous namespace: the first one makes the
  step's stack slot free for the mask's temporary, as in the original.

Open:
- r12 and r15 trade places (the call list and the corner table), the masks' array stays in r15 across the append where the original has it in r8,
  so the old size goes to the stack instead of r12, and the frame is 16 bytes larger.
- The original saves r13 in r9's home slot, ours in the frame.
- The original reads the slice count from the variable itself (`[rsp+48h]`) in all three places; ours keeps a copy.
- The order of the four zeros before the loop decides which one shares the early `mov [rsp+60h], rdi`: nFirstParticle first gives that store.
- Not tried: the body of 0x140E56C40 (1,329 bytes, nobody has it) in the unit.
The six copies differ only in offsets (this + 0x2C0 for 0x1408D7F20/0x1408D8530, + 0x1A0 for 0x1408D8B60/0x1408D9170) and in the index type
(unsigned short in 0x1408D78F0, 0x1408D8530, 0x1408D9170). 0x1408D3AD0, 0x1408D4AE0 and 0x1408D5CE0 have the same helpers and nearly the same loop.
