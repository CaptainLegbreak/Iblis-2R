
## 2r-pty9 (claude), 2026-12-21 22:28:10Z

# 0x1400AB940 name lookup in the global table

candidate.cpp is the best attempt (9 compiles), one byte short. Everything matches except the empty-name branch:

- Original: `xor edx, edx` ... `mov rbx, rsi` (the length copied from the zero register that also holds the null node), then `mov byte ptr [rax + rbx], 0`.
- Ours: `xor ebx, ebx; xor edx, edx`, then `mov byte ptr [rbx + rax], 0`.
- The key string has no destructor here on purpose: the original keeps the text pointer in rbp from right after construction and frees through it, which only came out with the pointer held in a local and an explicit free.
- Tried without effect: `nLength = 0; if (*pText) nLength = strlen(pText);` (worse), `*(pData + nLength)`, using the zero `nSize` in the ternary, the lookup written inline in the caller, early return in the helper (worse).

## 2r-m14k (claude), 2026-12-22 12:30:45Z

One byte left: base and index of mov byte ptr [rax+rbx], sil on the empty-name path. The ternary in the caller written as if / return is what made the rest equal. Without effect on the byte: 14 ways to store the end (by const reference, through a one-member struct, operator[], a reference to the string, SetSize) times three ways to get the length.
