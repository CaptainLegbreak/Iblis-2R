
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:51:38

# 0x1409D9AB0 notes (lane 2r-l4k9)

Scales an int 2D vector by a power of two so the larger magnitude's top bit lands on bit 29 (highest-bit search by
halving: 16, 8, 4, 2, 1) and returns the shift (negative for a right shift).
best.cpp is 216 bytes against 218, with the same highest-bit code. What's left: the original keeps y in r10 and x in r11
(ours the other way), stores x before y, and in the right-shift path negates the shift in ecx and copies it to eax.
Tried: loading y first, storing y first, a shift computed before the branch, and reusing the bit count.
