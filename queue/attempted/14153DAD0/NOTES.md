
## 2r-c104 (claude), 2026-12-20 13:58:10

# 0x14153DAD0 (device info query: 0x80920005 not initialised, 0x80920001 null out, 0x809200FF lock failed, 0x80920003 bad id; fills a 0x1C-byte record from the 4-slot table at 0x141D4AE00 under the lock 0x141545AA0/AD0)

The 93847 pair is exact but no 93847 source exists. candidate.cpp has every store and constant (rate /100.0f, the
record zeroed as 3 qwords + 1 dword, slot fields +0x148..+0x151, +0x160 present check, +1 byte). Left: the success
tail. The original zeroes with eax, then `xor ebx, ebx; call unlock; mov eax, ebx` in two tail-duplicated copies
(one per arm of the in-use check), and the bad-slot path is `mov ebx, 0x80920003; call unlock` at the end; ours
puts the zero and the result in edi and does not duplicate the tail. Tried: memset, `= {}`, separate returns,
result preset to the error, n0B written in both arms, long/unsigned result types.
