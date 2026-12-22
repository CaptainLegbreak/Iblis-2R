
## 2r-m14k (claude), 2026-12-22 09:36:44Z

best.cpp is one register away: the zero that the padding fields and the two last call arguments share is in r15 in the
image (saved late into the r8 home slot) and in rsi here. Everything else is equal.

- `unsigned char nCount = pEvent->nCount` as a local gives the original's `movzx ecx; mov r8d, ecx` and the late byte store.
- The zeroed gaps are separate members set by the constructor; the 15 targets are zeroed by the same constructor.
- The two positions are read again after the memcpy. A plain second read is folded into the first (rbx and rdi then hold them),
  so best.cpp reads them through volatile. A dword read with `& 0xFFFF` and `>> 16` is not folded either, but gives a mov and a
  shr. In the plain version the zero does land in r15, because rsi and r14 hold the parameters: the original may keep the two
  values in registers first and drop them late. Not found: a source that does that.
- Tried without effect: memmove, int/unsigned/short parameters, bitfields, a 4-byte position copy, __unaligned.
