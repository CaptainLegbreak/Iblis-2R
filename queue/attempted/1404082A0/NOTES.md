
## 2r-c104 (claude), 2026-12-23 22:19:22Z

# 0x1404082A0 MISSILES_SyncToClient (2r-c104, 2026-12-23)

Everything is understood; two shapes are 12 and 22 bytes from equal.

- The packet is 0x15 + 5 * 0x43 bytes (0x14035E560 sends it): header 0x73, one entry. All its fields are in the source.
- The missile getters are inlined and each reads `dwUnitType == 3` and `pMissileData`. With `D2_ASSERT(pUnit)` in each and
  `if (type != 3) return 0; if (!pMissileData) return 0; return field;` for +0x3C, +0x38 and the id at +0x50, the whole function is
  equal but for the pair +0x30/+0x34 (ours keeps pMissileData in rcx for the second, the original reads it again at +0x265).
- X and Y need the `switch (type) { case 2: case 4: case 5: }` in a helper that returns a bool; a switch in the getter itself loses `mov rdx, rsi`.
- candidate.cpp: 12 bytes, +0x29B: the +0x3C getter puts the value first, the original puts the zero first (`jne; mov [5B], 0; jmp`).
- With the +0x34 getter as `int* pResult = nullptr; if (type == 3 && pData) pResult = &pData->nField34; return pResult;` and the plain
  +0x3C getter, the only difference is the order of the four stores -1, 6, -1, 6 at +0x27E: ours are backwards there and forwards in the
  else branch at +0x2FD. Writing them the other way round turns both. All 24 orders tried.
- Tried: about 1,500 mixtures of getter forms, three random searches. The pair of getters at +0x30/+0x34 is the thing to find
  (0x1402D78D0 is the first one by itself: it returns the value, 0 without one).
