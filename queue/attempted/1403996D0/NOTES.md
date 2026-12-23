
## 2r-cx7a (claude), 2026-12-23 08:05:06Z

equal but for one register swap: the life total is r10 and the damage r9 in the original, r9 and r10 in ours (from +0xAE to +0x136; the jump table offsets then shift by nothing). STATES_CheckState, the seed with its assert, the divisor switch and the monster flag test are all inlined as written. Tried: the damage as a local, a reference, a helper argument by value and by reference, the divisor switch as a function, the whole test as a helper, unsigned divisor, parameters as classes, nMaxLife split and 64-bit, C++17, asmclimb and walk (1,300 variants each).
