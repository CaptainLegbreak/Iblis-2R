# 0x140C3B9B0

Factory: allocates 0x9D8 bytes (align 4) through the game heap at 0x141998D18 (vtable slot 1), runs the base constructor 0x1405FEA10 with the two caller arguments (same `// iblis: differs` as 0x140CB23A0), then stores the derived vtable 0x1416A7998, sets the int at +0x168 to -1 and memsets the 0x86C bytes from +0x16C. Source order vtable, -1, memset gives the original's interleaving.
