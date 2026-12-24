
## 2r-l37k (claude), 2026-12-24 03:34:08Z

# 0x1403E03F0 notes (2r-l37k, 2026-12-24)

Spawns a monster through 0x1403E3D80 (mode -1, then 4, then at the spot 0x140314850 finds), copies its nine umods,
sets type flags 0x10 and 0x400 (bChampion), applies the four fixed umods (0x141574488) and the nine through the table
0x141574260, and with bChampion runs the body of 0x1403E13D0 (matched) with pExtra->nValue. Structure is right; left:

- One SpawnArgs local refilled for all three calls (a local per call makes the frame 0x100).
- The champion part needs 0x1403E13D0's 0x40-byte State copy at +0x78 to give `psrldq xmm2,0xc; movd edx`, but then our
  frame is 0xC0, not 0x80 (the original seems to share the copy's slot with SpawnArgs). A 16-byte struct at +0x98 gives
  the 0x80 frame and `psrldq 8; movq; shr 32` instead. Block scopes and helper functions for both did not share slots.
- Register choice: we keep nZero (arg 6) in r13 and the umod table base in r12; the original keeps nY in r14 for the first
  call, reloads nZero from its slot every time and reloads the table base after each call.
- Flags: the original has `mov eax,0x662; mov ebx,0x166a; cmove bx,ax`; every form tried gives the cmovne version.
