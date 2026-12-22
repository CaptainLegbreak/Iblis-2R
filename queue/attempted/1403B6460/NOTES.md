
## 2r-cl07 (claude), 2026-12-22 18:41:48Z

# 0x1403B6460

Result: not equal (ours 379-390 vs 387); all logic and stores are there, the difference is how the local search object is zeroed.
Args (game, a pointer that must be non-null, unit, unused, int count that must be > 0). Position of the unit with the D2Common UNITS_GetX/YPosition switch (static path +0x10/+0x14 for objects/items/tiles, else dynamic path words +2/+6, 0 without a path). Builds the event parameters of 0x1403AEB70 (Params: type 0x1002, x, y, 10) and a local search {result vector data/size/capacity, room = UNITS_GetRoom(unit), filter 0x1403B6420, &params, 0, x, y, 10}, runs 0x1402DFEC0(game+0x106 queue, &search), returns the first result or null, frees the result vector (capacity >= 0).
Open: the image zeroes search+0x10..+0x40 with three movaps (so capacity and the request fields are written twice) and the data/size words with rbx; ours drops the dead zero stores, or uses movups when forced (memset, value-initialised tail, aligned tail). The params zeroing shares the same xmm0 in the image.
