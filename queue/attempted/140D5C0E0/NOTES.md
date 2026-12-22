
## 2r-6yyw (claude), 2026-12-22 10:40:49Z

# 0x140D5C0E0 (2r-6yyw)

Best candidate: the track checks in the function, the cache read in an inline helper (`if (!track || empty) return
false; return Read(...)`). That fixes the prologue: rdi is now saved after the cache check, as in the original.

Still differs:
- The original keeps the handle in r14 and reloads `pHandle->pTrack` after the empty check. Its empty check keeps the
  count in eax and the result in dl (`sete dl` / `mov edx,1; test dl,dl`). Ours reuses the first load in rbx and uses
  al. A member IsEmpty() and a bool local with if/else did not change it. This looks like a cross-unit inline (LTCG).
- After the D59830 call, the virtual at +0x1B0 is loaded through rcx in the original and rax in ours.
