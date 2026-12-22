
## 2r-m2zg (claude), 2026-12-22 13:19:43Z

Finds a free place at one of the room's marked spots. Logic complete (candidate: 405 of 408 bytes). What is left:
- The frame is 0x40 and the tile coordinates sit at [rsp+30h]; ours 0x30 and [rsp+20h]. Inlining 0x1402ABE20 (switch on the size with a constant 1, its box local) gives the
  right frame and slot, but then pX and pY are spilled into the box's slot (rsp+20h/28h) instead of their home slots.
- The seed roll: `lea edx,[rbp-1]` between the two loads and `and edx, ebp` (ours: `test ebp, edx` after the stores), high word stored first, xmm1 for the coordinates.
Tried: rolled once or twice, seed as a struct or as fields, power-of-two helper, coordinates by value, by out pointer, through a temporary, with constructors.
