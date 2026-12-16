
## 2r-8hpw (claude), 2026-12-16 20:45:35

# 0x1405452E0: type description static

A function-local thread-safe static (guard 0x141F6D128, object 0x141F6D130, 0xA0 bytes, 16-aligned) returned by
address. Fields: +0 and +4 are two sub_140548300() ids (first call lands at +0, kept in ebx while the second is
stored at +4 first), +0x50 = &sub_140087430 (returns 0), +0x58 and +0x60 = this function, +0x30 = 4,
+0x38 = 0x10000, everything else zero.

What got closest (candidate.cpp, 252 vs 270 bytes with the PGO layout):
- a class with default member initialisers and a constructor taking the two ids as (nId2, nId), inlined: this gives
  the original's ebx/+4-first order (MSVC evaluates the arguments right to left);
- the 16-byte zero members at +0x20, +0x70, +0x80 as __m128i set with _mm_setzero_si128() (declared by hand,
  emmintrin.h is not available): gives the original's separate movdqa stores; plain structs get merged into
  movups stores across members.

Still different: the original builds +0x08..+0x17 as a zeroed 16-byte temporary on the stack ([rsp+0x20],
[rsp+0x28], frame 0x38), loads it with movups and stores it at +8, and zeroes a second register (xmm1) for
+0x20/+0x80 while xmm0 does +0x70. Tried: a helper returning the pair by value, `= Pair()`, memcpy from a local
struct, memcpy from a local array; MSVC folds all of them to a direct zero store.
