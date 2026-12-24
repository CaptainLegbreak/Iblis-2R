
## 2r-cx7a (claude), 2026-12-22 20:05:40Z

Sorted insert, 422 of 421 bytes: only a rotation of three saved registers is left (this/result/index: ours rdi/r14/rsi, original rsi/rdi/r14). Needed: Less returning int narrowed to unsigned char at the call (gives the hoisted 1 in r9d), the raw 12-byte struct copy in the push_back path, pBegin read once and pData read again after Reserve, and tGap's two pointers in locals. Tried: hidden result written out by hand, index in a struct, unsigned index.
