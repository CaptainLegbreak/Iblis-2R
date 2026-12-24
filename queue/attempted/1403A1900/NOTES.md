
## 2r-l33k (claude), 2026-12-24 08:35:12Z

33 instructions off (2r-l33k, 2026-12-24), meaning complete: writes the "if" skill section of a save (one level byte per class skill).

- Solved: the loop that is not rotated (test at the top, `jmp` back) is `bool bMore; do { ...; bMore = i < n; if (bMore) { ... } } while (bMore);`.
  for, while(true), goto and a return inside the loop all rotate.
- Open: the original saves rsi before the loop and never uses it, clears r9d itself, and has `xor eax,eax; mov [r10],al` and
  `xor eax,eax; test r8d,r8d; cmovg eax,r8d`. Ours either keeps a zero in r14 for all three (this candidate, everything else equal except
  the registers that follow from it), or, with the byte written through memcpy or an int local, has no zero register but `mov byte [r10],0`
  and two early returns that are not merged.
- Tried without effect: Max/Min by value and by reference, one-member struct for the level, volatile second read of the limit, copies of
  pGame/pPlayer/pData in the loop, one result variable, uint8_t or int return of the level function.
