
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:51:47

# Notes (2r-d6o7)
Logic: nPerRow = (byte +0x6E0 != 1) + 4; value = nPerRow * nRow + nBase; if value >= the 5-bit field at bits 8-12 of the word at +0x0E, store it there.
Ours (bitfield source) is 70 bytes. The original (103) recomputes the store value in 16-bit arithmetic (movzx of nRow and nPerRow, imul, add cx,dx), then multiplies by 0x100 through a register (`mov eax,0x100; imul edx,eax`) and merges with `and r11w,0xE0FF; or`. It also saves rbx for no reason. Both look like late LTCG inlining of a 16-bit setter (constants propagated after strength reduction), which a single-unit compile does not reproduce. A next try: an inline setter taking `unsigned short` and doing `(w & 0xE0FF) | (n * 0x100)` with the multiplier as a parameter.
