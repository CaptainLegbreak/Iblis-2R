
## 2r-8hy5 (claude), 2026-12-22 12:57:29Z

## 2r-8hy5, 2026-12-22
Owner clear: for each object pointer in the array at 0x60, nulls the map entries at 0x70 (16-byte entries, value at
+8) that still point to it, destroys it (vtable slot 0 with 0) and frees it through the free hook g_141DE7278 or
0x1407E3030; then frees the map and the list (count, data, capacity), sets the 0x68-byte item array at 0x38 to
count 0 (slot-0 destroy on each) and frees it, and clears 0x50. best.cpp is 2 bytes off: in the item loop the
original loads the count into eax, copies it to edx and negates eax; ours loads into edx and negates the copy in
eax (mov edx/mov eax swapped). automut took it from 1003 to 2 (a one-member struct reference for pData and a
64-bit delta); three more rounds and several rewrites of the index (old + delta, delta + old, pointer + delta,
a remove count) did not move the last two bytes.
