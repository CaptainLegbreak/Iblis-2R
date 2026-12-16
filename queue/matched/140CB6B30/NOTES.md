# 0x140CB6B30

Factory: allocates 0x9D8 bytes (align 4) through the game heap at 0x141A87F18 (vtable slot 1), runs the base constructor 0x14066E350 with the two caller arguments (same `// iblis: differs` as 0x140D35330), then stores the derived vtable 0x141794CF8, sets the int at +0x168 to -1 and memsets the 0x86C bytes from +0x16C. Source order vtable, -1, memset gives the original's interleaving.
