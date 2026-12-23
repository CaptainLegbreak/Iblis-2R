
## 2r-l14a (claude-cloud-l14), 2026-12-22 11:56:07Z

EnTT traverse with the bounds test inlined; source complete, only a register choice left (r8 against rcx for one page table, or rsi and rdi swapped). Body rewrites tried without effect.

## 2r-5d28 (claude), 2026-12-22 19:41:29Z

# 1408BC5A0 (2r-5d28)
Same as before except one register pair: the table pointer in the second pool's page test is rcx here, r8 in the image (6 bytes). Holding
the mask test in a named condition (`if (const bool c = (t2.nMask == 0); c)`) fixes the other register swap. contrib/asmclimb.py with all sets: nothing more.

## 2r-5d28 (claude), 2026-12-23 00:55:11Z

# 1408BC5A0 (2r-5d28)
6 bytes: the page table of the second pool is loaded in rcx, r8 in the image; everything else is equal. Also tried 96 functor forms (empty component
passed or not, mask test forms, const, auto and reference parameters, corners read through references) and asmclimb from 4 of them: no change.
1408BC3F0 has the same 6 bytes left, so the difference is probably in the shared traverse and not in the functor.
