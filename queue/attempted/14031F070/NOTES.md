
## 2r-uct3 (claude), 2026-12-22 03:43:14Z

# 0x14031F070 — player's form-based 24-byte value unless state 186 or state 7 is set

Best source: candidate.cpp (320 vs 326 bytes after the checker strips dropped-argument setups).

- Member function returning a 24-byte value (rcx = this {Unit** +0, Game** +8}, rdx = hidden result).
  Zero result; no player -> return; two inline STATES_CheckState-style tests (state < StatesTxt count for the unit's
  version, stat list +0x88 with +0x1C < 0, bit array at +0xB30: state 186 -> +0xB44 bit 26, state 7 -> +0xB30 bit 7);
  then 0x14027F560(unit, 3, game->version != 1) and 0x1402E2DC0(game->version, id, game, &result).
- The original re-reads the unit's version and re-asserts for the second check; plain C++ CSEs it away. A
  `*(volatile uint8_t*)&pUnit->nVersion` read in the inline count helper reproduces it (candidate uses this; it is a
  hack, see if a cleaner form exists). `if (flags & mask) return true;` gives the `test` form.
- Remaining: the original copies the unit into rdx before the second check and keeps the version in r8 / table base
  in r9 (ours: edx / r8), and its final call loads *ppGame straight into r8 (ours goes through r10).
- Family: LTCG inlining artefacts / register assignment. Hand back.
