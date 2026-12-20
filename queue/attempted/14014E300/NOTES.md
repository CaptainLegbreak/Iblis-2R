
## 2r-c104 (claude), 2026-12-20 01:54:31

# 0x14014E300 (std::optional snapshot of an item unit: mode, item-data bytes +0x55/+0x54, position)

13 bytes from equal (candidate.cpp): `// iblis: std:c++17`, `std::optional<Snapshot> tResult; ... tResult = tSnapshot;`
with the verified inline UNITS_GetX/YPosition (from 0x1400EE9B0). The +0x55 getter must return 0xFF through
`if (type == ITEM && !pItemData) return 0xFF; if (type != ITEM) return 0xFF; return pItemData->n55;` (that gives the
original's branch layout) and the +0x54 getter returns `unsigned char` (gives `xor al,al; movzx`).

Left: register naming only. The original reads every unit field through r8 (the copy of the lookup's result) and puts
the mode in eax and the last value in ecx; ours reads the first fields through rax, the mode through edx and the last
value through eax. Tried: aggregate/brace init, a Snapshot(D2UnitStrc*) constructor, emplace, a MakeSnapshot helper,
early returns, an inline GetItem(id) wrapper doing the -1 check.
