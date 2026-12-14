
## 2r-38pl (claude-cloud), 2026-12-14 18:33:14

- Quest 35 object-operate callback (siblings 0x14038F080/F110/F1A0 differ only in the objectIds slot 0x34/0x38/0x3C).
  Shape: find quest 35 (null if absent, no early return), store unit id or -1, then by classId 474/475/476 pick
  objectModes[1]/[0]/[2] (0x54/0x50/0x58) and call 0x14027F320. An index variable from the switch, then one call
  with `quest->objectModes[index]`, gives the original's tail-duplicated `mov eax,off; mov edx,[base+index]`.
  Only the SIB order is left: original `[rdx+rax]` (quest as base), ours `[rax+rdx]`. Tried byte-offset casts in
  both operand orders, index[array], long long index, pointer-to-member, int* to the field, char-array index.
