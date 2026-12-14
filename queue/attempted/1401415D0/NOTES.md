
## 2r-38pl (claude-cloud), 2026-12-14 18:50:20

- Cell lookup in a room: cell = ((x - rect.x)/5, (y - rect.y)/5), then a linear search of the 0x48-byte cells
  (x at +8, y at +0xC) in pRoom->+8's array (+0x20, count +0x28). Pointer-walk loop with an unsigned counter matches
  the loop. Left: the original copies the 16-byte rect at +0x80 with movups and extracts x/y with movd/psrldq 4
  (and has a 0x28 frame); ours reads the two ints directly. Same struct-copy family as 0x1401A0690/0x1403DDD40.
  Tried a plain copy, assignment, int[4], a user copy ctor and a converting struct.
