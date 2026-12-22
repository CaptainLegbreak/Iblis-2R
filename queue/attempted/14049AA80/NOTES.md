
## 2r-m14k (claude), 2026-12-22 09:37:05Z

best.cpp differs in the exits only. The image has all early exits jump to one epilogue and saves rbx, rsi, rdi and r14 up
front; here rdi and r14 are saved late and the epilogue appears twice.

- The type test must be `IsMonster(p) || IsPlayer(p)` with a null check in each helper: that keeps `cmp 1; je; test; jne`.
- The mode test as one positive condition `type != MONSTER || (mode != 0 && mode != 12)` is the closest.
- In the image `xor edi, edi` stands before the second type test: the zero is the default life and the default position.
- tools/pgodiag.py gives the shared exit, so this may be the profile's block layout.
