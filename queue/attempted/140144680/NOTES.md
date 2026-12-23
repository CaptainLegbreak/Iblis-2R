
## 2r-l34k (claude), 2026-12-23 23:02:58Z

# 0x140144680 (UNITSND_CheckLevelSpeech, D2R form): close (lane 2r-l34k, 2026-12-23)

best.cpp has every instruction of the original (502 vs 519 bytes after the assert strip). What got it there:
- UNITS_GetDataSet as `if (!pUnit) return 0;` (not an assert): the null player then goes to the one shared
  version-range assert block, as retail does.
- the "mark visited" loop over the entry's levels written with a pointer (`const int* pLevel`), not an index.
- SOUNDINST_IsSpeechPlaying inline over 0x141E122A0/0x141E122A8 with the record getter from 0x14010FC70.

Left:
1. Retail tests the player for null before it loads room->pRoomEx->pLevel->nLevelId and checks the data-set range
   after those loads. Ours: level id first, then the null test (level id first in source), or null test and range
   check both before the loads (data set taken first). Tried int/uchar data set, a tables local, inline vs forceinline.
2. Retail aligns the found loop (+0xF0) and the sound-instance loop (+0x160) to 16 bytes with nops; ours does not.
   May follow from 1, or be the profile.
