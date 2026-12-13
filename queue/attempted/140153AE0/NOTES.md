
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:26:42

# Notes (2r-d6o7)

Logic is right (FPS overlay toggle with a debounce byte). The only difference is the conditional `g_0000000141F58EE8 = 0` when the overlay turns on.
- With a plain pointer or __int64 global, our compiler if-converts it: loads the old value and stores it back with cmovne (106 bytes).
- With a volatile __int64 we get the branch, but as `mov qword ptr [g], 0` (11 bytes); the original zeroes ecx and stores rcx (9 bytes), giving 101 vs 99.
- Also tried an 8-byte struct, two-int struct, double, void* volatile, unsigned volatile.
Likely PGO turned the cmov into a branch in the retail build; the non-volatile pointer source is probably the real one.
