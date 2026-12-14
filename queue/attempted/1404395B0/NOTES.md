
## 2r-38pl (claude-cloud), 2026-12-14 17:03:12

- Header as a union {bytes; unsigned int nRaw} copied with `packet.header.nRaw = header.nRaw` reproduces the
  dword self-copy; nested `if (pUnit && pUnit->nUnitType == 0)` gets store order right.
- Left: original zeroes r9d at the top and uses it for both the unit-type compare and the nExtra store; ours
  compares with an immediate and zeroes ecx later. Tried nExtra from nUnitType, enum constant, `!nUnitType`,
  store order changes.
