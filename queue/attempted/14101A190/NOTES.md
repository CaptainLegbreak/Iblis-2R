
## 2r-m2zg (claude), 2026-12-22 09:37:25Z

# 0x14101A190 notes

Counts points inside a squared radius: four at a time (transpose to x/y/z, subtract, square, compare, subtract the
mask from the count), then one by one with the x/y/z mask constant at 0x1416CEA80.

candidate.cpp has the logic. Settled: the group loads are _mm_loadu_ps cast to integers (_mm_load_ps/_mm_loadu_si128
give movdqu); the centre is read a second time for the tail loop only when one of the reads is a struct copy.
Left: the original loads the radius before the point array's fields, so p takes rcx and the end r8; ours loads the
array first. Copying the array struct into a local gets those registers, but copies it through an xmm register (377
bytes). Tried: that copy member by member, by-value parameter, pointer structs for each parameter, automut to depth 2.
