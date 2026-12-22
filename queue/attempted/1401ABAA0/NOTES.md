
## 2r-7a4c (claude), 2026-12-22 11:25:33Z

# 0x1401ABAA0 notes

Option refresh: -1 when 0x1401AB8F0 says there is no value; otherwise builds the String "true"
(0x14005CDA0), compares it with the text from 0x140C03BA0 (inline length with an empty check, min length,
memcmp, then length difference) and stores 0 for "true", 1 for anything else; then frees the string unless
the capacity's top bit is set.

candidate.cpp is the same size with the same blocks. Still different:
- the original stores the result into +0x0C after the string is freed (the setne happens before); ours
  stores it before the free;
- because of that, registers differ: the original keeps the option in rbp and the result in rdi, ours the
  option in rdi and the result in rsi.
Tried: storing after an explicit scope, or through an inline helper returning bool. Both move the store
but then keep the raw compare int across the free and use two extra callee-saved registers (larger).
Caching pData in the destructor is needed (the original reuses one load for memcmp and Free).
