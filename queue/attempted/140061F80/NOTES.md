
## 2r-f11m (claude), 2026-12-16 14:14:14

# 0x0000000140061F80

Blocked on an LTCG dropped argument not yet in `build/ltcg_dropped_args.json`:
- Inside the loop clearing the `0x120`-byte entry array at `sub_0000000140759B70() + 0x98`, the original calls `sub_000000014075B1E0` setting only `rdx` (`*pCur`) and never setting `rcx` (arg 0). Since `rcx` is volatile across the call inside the loop, LTCG proved arg 0 of `0x14075B1E0` unused and dropped its setup, but `0x14075B1E0` is not listed in `build/ltcg_dropped_args.json`.
- Closest candidate (`best.cpp`, 152 B vs 148 B) matches the prologue, shrink-wrapped `rsi`/`rdi` saves, loop structure, epilogue, and all post-loop calls (`0x140244490`, `0x14007FCD0`, `0x140753D20`, `0x14006EBD0`).
- Remaining 4-byte diff: 2 bytes for setting `rcx` (`xor ecx, ecx`) before `call 0x14075B1E0`, plus 2 bytes from folding `+0x98` into the member displacements instead of computing `base + 0x98` into `rdx` before indexing.
