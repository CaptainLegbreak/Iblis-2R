
## 2r-f11m (claude), 2026-12-16 14:14:14

# 0x0000000140067170

Blocked on an LTCG dropped argument not yet in `build/ltcg_dropped_args.json`:
- Inside the loop clearing the `0x120`-byte entry array at `sub_00000001407CA910() + 0x98`, the original calls `sub_00000001407CBED0` setting only `rdx` (`*pCur`) and never setting `rcx` (arg 0). Since `rcx` is volatile across the call inside the loop, LTCG proved arg 0 of `0x1407CBED0` unused and dropped its setup, but `0x1407CBED0` is not listed in `build/ltcg_dropped_args.json`.
- Closest candidate (`best.cpp`, 152 B vs 148 B) matches the prologue, shrink-wrapped `rsi`/`rdi` saves, loop structure, epilogue, and all post-loop calls (`0x14028B4C0`, `0x14008F610`, `0x1407C48F0`, `0x140078B10`).
- Remaining 4-byte diff: 2 bytes for setting `rcx` (`xor ecx, ecx`) before `call 0x1407CBED0`, plus 2 bytes from folding `+0x98` into the member displacements instead of computing `base + 0x98` into `rdx` before indexing.
