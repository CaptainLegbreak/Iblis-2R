
## 2r-8hy5 (claude), 2026-12-14 05:46:33

# 140279D60

Presence bit then the unit's level (byte at data+0x9C for type-4 units) clamped to 0..255 in 8 bits, with one shared final write call (if/else shape in candidate.cpp gives the right layout). The original keeps the max-0/min-255 clamp as cmovne/cmovb on the zero-extended byte; our compiler knows a byte is at most 255 and folds the clamp away. Range-knowledge family.
