
## 2r-cx7a (claude), 2026-12-24 00:36:15Z

435 of 449 bytes, every instruction there; the original starts the loop's index from the register that counted the array's constructors down to 0 (no second xor), which frees r12 and lets it hoist the mask 0x7FFF... too. With the string's constructor behind a placement new the index is shared, but then ours tests the pointer (p11n, 445). Tried int and 64-bit counters, early return, do-while, a method or explicit constructor call, C++14 and 17
