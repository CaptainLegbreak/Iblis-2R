
## 2r-8hy5 (claude), 2026-12-14 18:22:31

# 0x1409A9C40
Sends the item to owner->+0x38 (flag 1) and owner->+0x28 (flag 9) with sub_140980790, then appends owner->+0x28->+8 to the slot array (count at +0, 0x30-byte slots from +0x30): value, used=1, state = state==2 ? 3 : 1. Same size; differs only in scheduling: the original restores rbx at the very end and stores used=1 before reading the state byte. Tried ?:, !=, and if/else for the state. Store scheduling.
