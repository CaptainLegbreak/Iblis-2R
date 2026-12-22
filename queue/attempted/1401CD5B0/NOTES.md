
## 2r-8hy5 (claude), 2026-12-22 05:36:56Z

# 1401CD5B0 (2r-8hy5)

For a monster (type 1) whose data (+0x100) -> spot (+0x18) record id is 0xA7 and whose spot coords (+0x24/+0x28)
are set: clears them, finds the room twice (UNITS_GetRoom + 14029DA80), resets collision (1402AC920, mask 0x100),
finds the room again and clears bit 0x1000 in its collision grid at the spot.

candidate.cpp is the same instruction sequence; only register colouring differs (the original keeps the unit/room
in rdi and y in ebx, ours unit/room in rbx and y in edi). The index must be a 64-bit row + column sum (two movsxd).
Tried: index forms (int, row pointer, 64-bit sums in both orders), reading y before x.
