
## 2r-8hy5 (claude), 2026-12-21 03:19:47Z

# 140FEDE00 — shared block factory (twin of 140FD8110, vtable g_1417BA220)

Best: candidate.cpp (16 bytes off), written as a real base/derived constructor pair with placement new.
Instructions and store order match; only the four saved registers are permuted (same as 140FD8110).
Tried flat stores, inline helper, by-reference params, return by value, and the class hierarchy: all 16 bytes.
