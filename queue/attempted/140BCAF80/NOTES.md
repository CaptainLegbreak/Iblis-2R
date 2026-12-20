
## 2r-5d28 (claude), 2026-12-20 00:20:09

# 140BCAF80 notes

Best: best.cpp, 2420 bytes against 2513.

- This is jeaiii's branchy integer-to-text (digit-pair table, magic multiplies
  t = 2^(32+N/5*N*53/16)/10^N + 1 + N/6 - N/8, shift, + N/6*4), with a size limit:
  each length case writes only when the length fits (`if (N < nSize)` compares against the
  constant, as the original does) and the function returns the length either way.
- 64-bit values: high = n / 1e8; when high fits 32 bits print it then 8 digits of
  n - high*1e8; otherwise print high/1e8 (up to 4 digits), 8 digits of the middle, then
  8 digits of the low part. The total length is checked once before the 8-digit groups.
  Computing the low part at the end (as here) matches the original's late `imul ebx, 1e8`.
- Remaining gap is register allocation: the original saves rsi in the prologue
  (`mov [rsp+0x10], rsi` before `push rdi`), keeps the value in rdi and its low half in ecx,
  the buffer in r10, the length in r8, and every 32-bit case has its own epilogue that
  restores rsi. 0x8637BD07 lives in esi in the 64-bit path. Ours keeps the value in r10 and
  returns through edx without rsi, which accounts for most of the 93 bytes.
