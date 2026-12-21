
## 2r-8hy5 (claude), 2026-12-21 03:19:15Z

# 140FD8110 — shared block factory (0x38 bytes, hook allocation)

Best: candidate.cpp (16 bytes off). Every instruction and store order matches; only the choice of the four
saved registers differs (ours rdi=shared, rsi=owner, rbx=result, ebp=nFirst; original rsi, rbp, rdi, ebx).
Tried: inline construct helper (23 -> 16 bytes), helper parameter orders, by-reference params, return by value
with a ref class. None moved the register choice. Likely needs the real class layering (block base + derived ctor).
Sibling of matched 1410C0580.
