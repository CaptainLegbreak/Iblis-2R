
## 2r-8osc (claude), 2026-12-22 12:13:22Z

Source: 93847's unpaired 14056EA10 with the retail damage structure (its constructor and destructor inlined) and the target-search helper inlined
(`if (!pUnit) return;`, position by value, callee with 10 parameters, arguments 8 and 9 dropped by the link). Everything matches except the order of the
instructions between UNITS_GetRoom and 0x1403ACFE0. Tried: 17 x 17 types and values for the two unused arguments, and ten spellings of the position
(members, aggregate, constructor, temporary; by value and by reference). 0x1404501F0 has the same call and matches with (0, 1), by luck of the pairing.
0x1403AE2C0 and 0x1403AE1C0 stop at the same thing.
