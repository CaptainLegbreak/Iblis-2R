
## 2r-7a4c (claude), 2026-12-22 12:57:26Z

# 0x14038C1D0 notes

If the busy flag (+0xA8) is clear and the unit stands in a town level (1, 40, 75, 103, 109), calls 0x1403B4430(game at +8, null, unit room, x + 10, y + 5, 121, null, 60, 1, 0); on success sets +0xA7 = 0 and +0xA8 = 1 and returns true. X/Y use the static path for unit types 2, 4, 5 and the dynamic path otherwise (as in 0x14034DF00).

Closest try (best.cpp, y and x into locals first) differs only in registers: the original reads the level id into edx (as if a town check were a call with the id as its second argument that the link inlined after setting up arguments) and keeps the unit in rbx and this in rdi. Tried an IsInTown helper, a level-id local and argument orders.
