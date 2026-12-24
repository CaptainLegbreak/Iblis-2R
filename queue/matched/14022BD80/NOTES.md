# 0x14022BD80

Returns an item's stat 0xC2 (layer 0): asserts on a missing item and on a non-item unit, then reads the stat through the stat list with the item's record.

- The stat read must be an inline helper with its own `if (!pUnit) return 0;` and early returns; written straight in the function, MSVC moves the no-stat-list return to the end.
