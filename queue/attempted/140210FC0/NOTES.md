
## 2r-c104 (claude), 2026-12-20 23:11:23

# 0x140210FC0 (any class skill with a level, cached in g_0000000141F6C9B8)

Best: candidate.cpp (345 vs 353 bytes; logic is complete, only layout/regalloc differ).
- The pUnit check is `pUnit ? pUnit->tableIndex : 0` fed to DATATBLS_GetDataTables: that is what lets the
  original share one assert block between the null unit and the version check (D2_ASSERT(pUnit) gives two blocks).
- Loop: records of the version's table (+0x11E8/+0x11F0, 0x2EC each), class byte at +0x2C vs dwClassId,
  skill found by id with owner GUID -1 (unit +0x100 -> first skill; skill +0/+8/+0x38/+0x44).
- Level clamp: max(level,0) compared with *tables->pExperience (+0x1500); on >= the original asserts the version
  again in the unsplit form `(unsigned char)(v-1) > 2` and reloads. Our compiler eliminates that second assert
  unless it is written in another form (GetMaxLevel2), and it hoists &g_aDataTables[v] into rbx (shl 4) where the
  original keeps rbx = table base and r11 = 2*v, and reloads g_aDataTables[v].pDataTables in the clamp.
- Tried: reading the version again from pUnit in the clamp/loop (worse), int version (worse), unsized array.
