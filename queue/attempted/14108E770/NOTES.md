
## 2r-7a4c (claude), 2026-12-22 09:58:11Z

# 14108E770 hash-set insert keyed by a shared string (murmur3 1407E73C0, triangular probing; equal key found -> its slot)

best.cpp (candidate.cpp) has the shape. Left:
- LTCG mod/ref: the original keeps pEntry->pKey in rbp across the hash call and only reloads it (`mov rbp,[rsi]`) on the path that went through the compare loop; the link knew 1407E73C0 writes nothing. `__declspec(noalias)` on the hash did not reproduce it here.
- the key's info word at +0x10 is read twice in the original (length mask, then the sign test for heap/inline text); ours reads it once. A bitfield form did not change it.
- r12 vs rbp for the mask, and the final `mov [r15], ebx` scheduled before the epilogue loads in the original.
