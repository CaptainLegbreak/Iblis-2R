
## 2r-pty9 (claude), 2026-12-19 22:50:48

Hash map erase by 32-bit key (murmur3 fmix32 hash, index chains, swap-with-last removal).
Best: 341 of 338 bytes. The second half (count update, re-link of the moved last entry, 24-byte copy, next[] fix-up) matches.
Remaining difference is the first lookup loop: the original keeps nIndex*4 in a register (lea r11,[rax*4]) and reloads pNext
separately on the miss path and the found path; ours hoists &pNext[nIndex] above the key compare.
Tried: while loop with found branch inside, for(;;) with break, removal as an inline member, a shared find-link helper (worse, 372).
Count update must be written as `n = nCount - 1; nCount = n;` (gives the original's load/dec/store).
Sibling functions 1405343B0 and 140D15C50 look like the same template.
