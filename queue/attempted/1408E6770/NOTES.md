
## 2r-8hpw (claude), 2026-12-19 23:52:20

# 0x1408E6770: sky light colour

candidate.cpp matches every byte except the save slot of rbx: the original stores it in rcx's home
(`mov [rax+8], rbx`, restored from `[r11+0x20]`), ours in r9's home (`mov [rax+0x20], rbx`, `[r11+0x38]`).
Same open problem as 0x14093E8D0 (a save slot that LTCG/PGO chose differently).

What got the body to match:
- Vec3 as an aggregate with no constructor: the address-taken locals draw the /GS cookie and the rbp frame.
- The speed vector as `__m128` with `_mm_shuffle_ps` lanes (`m128_f32[i]` lets the compiler sink the products past the calls).
- The flicker as an inline function taking the brightness as its argument, so `y * (flash * 4.2)` is computed before the calls.
- The amplitude defined before the phase; both after the flicker; the wave struct holds pointers to them.
- `_mm_sqrt_ss` for the length (no errno branch); the result picked through a pointer to the scaled or copied vector.

Tried for the save slot, no change: a fourth unused parameter, C++17, a const member function of the sky struct.
