
## 2r-m2zg (claude), 2026-12-22 08:30:08Z

Everything equal but the last step of the bucket hash: the image keeps the xored bytes in edx and works on two copies
(`mov ecx,edx; mov eax,edx; shr rcx,4; xor rcx,rax`), ours shifts edx itself (2 bytes short).
- The key is copied to the stack; without `volatile` on the byte reads our compiler turns seven of them into one 8-byte read and shifts.
- Tried: hash as unsigned/int/64-bit, one or two named copies, its own inline Fold(), the bytes xored in a loop, automut depth 1 and 2.
