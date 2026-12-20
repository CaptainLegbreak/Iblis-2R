
## 2r-uct3 (claude), 2026-12-20 00:12:45

# 0x14060C190 equality of two spans of 0x58-byte entries compared by their name (text, length)
- candidate.cpp is 5 bytes off: only rsi and rdi are swapped in the loop (original: rsi = other entry's length, rdi = this one's).
- Key steps to this point: a four-iterator equal helper (size check inside) fixed the size-division registers and the
  shrink-wrapped rsi/rdi saves; an inline operator== with min written `other < this ? other : this` and a 32-bit
  `(int)a == (int)b` length test gives the cmp edi,esi.
- Tried without fixing the swap: local length copies in both orders, swapped call operands, a free helper on the keys.
