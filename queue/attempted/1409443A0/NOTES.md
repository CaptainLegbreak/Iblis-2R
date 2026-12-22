
## 2r-7a4c (claude), 2026-12-22 05:27:07Z

# 1409443A0 (Event remove, the counterpart of the matched 140944480 Add)

candidate.cpp is the same size as the original (220 bytes), 30 lines differ.
Found: the element copy is a 16-byte byte loop (`for k < sizeof(Delegate)`), which MSVC vectorises into the original's overlap check + movups; memmove gives a call instead. The data pointer is loaded after the count test, and the change counter is volatile (load, inc, store).
Left: the data pointer sits in rdx and the handler's object in r9 (swapped), and the item address is folded into one register (`shl; add rax,rdx; cmp [rax]`) where the original keeps the byte offset in rcx and compares `[r9+rcx]`. Tried: offset-first and explicit base+offset spellings (no change), and `&pItems[i]` (the compiler then scales by `add rcx,rcx; *8`, 236 bytes).
