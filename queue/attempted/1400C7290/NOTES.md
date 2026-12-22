
## 2r-7a4c (claude), 2026-12-22 12:48:24Z

# 0x1400C7290 notes

Sets a 0..3 mode (asserted), blocked while lock flag 0x141D6C360 is set unless mode 0, or while 0x141ED229C is set unless mode 2. Stores the mode, asserts the player unit, then: 0 clears 0x141ED2344; 1 calls 0x1400C7520(0) and sets 0x141ED230C to a seed roll % 224 + 32 (player seed at +0x28); 2 tail-calls 0x1400C7060; 3 clears 0x141ED2274.

Closest try (best.cpp): `int nMode` with `D2_ASSERT(nMode >= 0 && nMode <= 3)` and a switch matches everything except the case-1 tail: the original copies the 64-bit seed to rax before storing the low half, and forms the result with `lea eax,[rcx+32]` where we get `add ecx,32`. Tried high-first stores, a 64-bit store, reading the low seed back, a limited-random helper, an int-returning helper and operand orders.
