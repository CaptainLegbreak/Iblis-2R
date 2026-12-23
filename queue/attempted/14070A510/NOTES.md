
## 2r-cx7a (claude), 2026-12-23 04:19:26Z

365 of 366 bytes, same code, registers and one constant copy differ. Solved: the component is an aggregate of two 16-byte vectors that hold an __m128 (that gives movaps to the frame but movups into the pool) and one 8-byte zero; the first (0,0,0,1) is a literal, the second a constant global at 0x141659A70; emplace first, then store *pValue. Left: the original keeps the key in edx and the found entry in r9 (table rbx, hint slot rsi), ours copies the key to r9d and uses rdx for the entry (table rdi, hint slot r14); the constants sit in xmm1/xmm2, ours xmm0/xmm1. Tried: hint/first/end orders, key by reference or as entt::entity, lambda searches (388+ bytes), open-coded search (404), asmclimb 400 s.

## 2r-cx7a (claude), 2026-12-23 05:22:59Z

Second look, no closer: holding the key, the hint, the ends or the table in a one-member struct changes nothing; the key still moves to r9d and the found entry takes rdx, the other way round from the image.
