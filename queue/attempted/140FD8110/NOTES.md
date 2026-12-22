
## 2r-8hy5 (claude), 2026-12-21 03:19:15Z

# 140FD8110 — shared block factory (0x38 bytes, hook allocation)

Best: candidate.cpp (16 bytes off). Every instruction and store order matches; only the choice of the four
saved registers differs (ours rdi=shared, rsi=owner, rbx=result, ebp=nFirst; original rsi, rbp, rdi, ebx).
Tried: inline construct helper (23 -> 16 bytes), helper parameter orders, by-reference params, return by value
with a ref class. None moved the register choice. Likely needs the real class layering (block base + derived ctor).
Sibling of matched 1410C0580.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:59:51Z

# 0x140FD8110 — lane 4 (2r-l4k9), released

best.cpp is the earlier 16-byte source (saved-register choice only). Tried this time: a real class layering
(base block with counts and the back pointer, derived block with owner/shared/ints, placement new), and the
factory written as the reference's constructor (returns this). Both give the same register choice as before
(ours rdi=shared, rsi=owner, rbx=result, ebp=first; original rsi, rbp, rdi, ebx), and the class form also moves
the base vtable store. Not a source-shape problem as far as I can tell.
