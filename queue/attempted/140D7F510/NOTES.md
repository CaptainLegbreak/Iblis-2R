
## 2r-iale (claude), 2026-12-21 12:00:10Z

Validates a sound handle and forwards flags 0x5F to 0x140D98D60.

202 bytes each. One byte differs at +0x19, 44 vs 4C. MSVC copies ECX into R9D where the original copies RCX into R9. A 64-bit handle swaps R9 and R10, differing in six bytes. Tried a separate system search, signed and unsigned handles, a pointer and a two-field handle.
