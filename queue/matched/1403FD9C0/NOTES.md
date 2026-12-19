# 0x1403FD9C0 pass the unit's room and position on

- Reads Y, then X with the inline UNITS_GetY/XPosition from 0x140413030 (static path for objects, items and
  tiles, dynamic path words otherwise), then calls 0x1404313D0(game, UNITS_GetRoom(unit), x, y); returns 1.
- The room goes into a local before the call; passing UNITS_GetRoom straight in moves its `mov rdx, rax` first.
