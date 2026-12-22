
## 2r-cx7a (claude), 2026-12-22 21:35:36Z

Everything matches but one register and what follows from it: the original keeps the 'masked' flag in dil (saved in the home slot, so it has a 20h frame), ours in cl (no frame): 394 of 444 bytes. Something keeps rcx busy while the flag is live. Right as it stands: the output pointer and the flag in one-member structs, pEnd computed before the stride is read, a barrier in the first SIMD loop (or the two loops merge their compare) and in the scalar loop (or it is unrolled). Tried testing the flag twice (threaded away), unions, volatile, reading the output struct again, pLast earlier.
