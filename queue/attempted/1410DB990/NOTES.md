
## 2r-oahk (claude), 2026-12-22 09:29:32Z

# 1410DB990 notes (2r-oahk)
- The 8-byte loop (formats 8 and 9) is exact with a 64-bit block index beside the `i += 16` counter; `pSource`/`pDest` walked as pointers keep two induction variables there.
- The 16-byte loop: retail walks one pointer, pDest + 8 (the color half), and reaches the source as [delta + p]. An index gives one pointer at +4, a walked pDest with an indexed source gives +8 but two pointers. Both forms, structs, helpers and halves tried (about 90).
- Also left: `mov eax,[r9]` (the first field) is the factor loaded before the branch; ours loads the second.
