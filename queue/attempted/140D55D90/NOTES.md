
## 2r-cl07 (claude), 2026-12-22 10:07:37Z

# 0x140D55D90 (192 bytes)

Reads the current difficulty name (UI +0xd0 -> +0x190 -> +8), maps "Nightmare" to 1 and "Hell" to 2 (else 0) with an inline byte-compare loop, passes it to 0x140824160 on the 0x140CA6090 setting, then tail-calls 0x140675990.

candidate.cpp has the right logic and shape; only the register choice in the two compare loops differs (the original keeps name+1 in r8 for the second loop and copies it to rcx for the first, with the loop char in eax; ours swaps those roles, adding REX bytes and a loop-alignment nop: 199 vs 192 bytes).

Tried: unsigned/signed char, do-while vs while vs for, swapped arguments, if/else vs ternary vs two ifs, forceinline, temp for the getter result. None changed the allocation.
