
## 2r-m2zg (claude), 2026-12-22 08:30:08Z

Everything equal but the last step of the bucket hash: the image keeps the xored bytes in edx and works on two copies
(`mov ecx,edx; mov eax,edx; shr rcx,4; xor rcx,rax`), ours shifts edx itself (2 bytes short).
- The key is copied to the stack; without `volatile` on the byte reads our compiler turns seven of them into one 8-byte read and shifts.
- Tried: hash as unsigned/int/64-bit, one or two named copies, its own inline Fold(), the bytes xored in a loop, automut depth 1 and 2.

## 2r-9ydx (claude), 2026-12-22 13:12:27Z

Same size, 15 bytes: only the hash and its shifted copy trade ecx and edx. What got it here:
- the key is a local copy of a struct { unsigned char aBytes[9]; }, and the hash is the loop of matched 0x140B66580
  (`unsigned int nHash_ = 0; unsigned int& nHash = nHash_; for (i = 8..0) nHash = tKey.aBytes[i] ^ nHash;`).
  Writing the nine xors out makes the compiler load the first eight bytes as one word and shift.
- `add edx,-4 / cmp edx,1` (instead of `sub edx,4`) comes from an inline helper
  `Unlock(Mutex*, unsigned int nMode) { if (nMode != 4 && nMode != 5) ReleaseMutex(...); }`; written in place it is `sub`.
- Reading the bytes through `const volatile unsigned char*`, xor by xor, gives edx for the hash but drops the extra copy (269 bytes).
Tried about 1,500 random forms: fold helper, lock guard struct, lock getter member, index variable types, direct double index.
