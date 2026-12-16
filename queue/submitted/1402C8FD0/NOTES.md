# 0x1402C8FD0 move a room into one of the level's four room lists

- Returns if the room already has this list type (byte at 0x70).
- Unlinks the room (prev at 0x38, next at 0x1B0) when both links are set, then, for type < 4,
  links it after the list head at pLevel1C8 + type * 0x1C0 + 0x130 and stores the type.
- The index is widened to 64 bits before the multiply (imul rcx, r9); an int multiply gives imul edx.
- The type is read as a byte (movzx dl) though the tree declares int: marked `// iblis: differs`.
