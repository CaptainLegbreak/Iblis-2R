
## 2r-7a4c (claude), 2026-12-22 06:38:44Z

# 0x1413CFB50 (lite message ByteSize: repeated string field 1 at +0x38/+0x40, optional strings at +0x50 and +0x58)

candidate.cpp is the right size; 8 bytes differ: `this` is kept in r9 and the loop count in r10, the image has them
the other way round. Everything else is equal.
- The has-bit tests need `bool HasFlag(int n) const { return (nHasBits >> n) & 1; }` (gives `shr eax,1; test al,1`
  and `shr r8d,2; test r8b,1`); masks or bitfields give `test r8b,2`.
- Tried for the swap: the count in a local first (puts `this` in r10 as in the image, but the count is then
  sign-extended up front, 13 bytes off), the local after the add, an unsigned index, a named element pointer, a
  const copy of `this`. Template: matched sibling 0x1413C1B80.
