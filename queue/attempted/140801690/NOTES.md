
## 2r-7a4c (claude), 2026-12-22 03:09:32Z

# 140801690: rebuilds an AkArray of counted references at +0x28 (RemoveAll, which releases each one
# and frees it through the 0x141DE7278 hook or 0x1407E3030), then adds every source entry at +0x18
# that isn't already in it (Exists, then AddLast with an add-ref)

candidate.cpp: 264 bytes against 268.

The release loop matches the original's shape, including `neg; movsxd; jns` and `add 1; js`. It
was written literally as a negative index from the end pointer
(`for (int i = -(int)n; i < 0; ++i) pEnd[i]`), with the element read into a local and an inline
Release. Pointer loops and 0..n index loops give other code. One register still differs (edx
against r8d).

The add loop also matches, apart from one thing. After the Exists search, the original reads the
length again (`mov edi,[r15+30h]`) before AddLast, where ours reuses the copy from the search. That
copy is the missing 4 bytes. The rest is register allocation and home-slot order (rbx/rsi at
+0x18/+0x20).

Tried with no change: Exists returning a pointer (275), and `return j != nLength` (same size, but it
tests in another place).
