
## 2r-8hy5 (claude), 2026-12-14 11:37:59

# 0x1413A8470
Destructor body: frees buffer at +0x50 (cap +0x60), destroys the small-buffer callback at +0x28, frees buffer at +0x00 (cap +0x10).
Logic and every instruction match except the frame: the original holds `this` in rsi and saves/restores rdi (shrink-wrapped)
without ever using it, a leftover of LTCG optimisation. Ours uses rdi and no extra save (10 bytes shorter). Saved-register permutation.
