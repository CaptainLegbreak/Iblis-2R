
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:01:51Z

# 0x14053FA70: EnTT type_id<T>() for an unnamed type: index from the shared counter (static 0x141F6D080, guard
0x141F6D0E0), the id is the same static read again, empty name

candidate.cpp (TypeInfo as in verified 0x1408359A0, two inlined type_seq reads) gets the two guarded inits and the
result stores; 216 vs 220 bytes under the PGO layout. Left: the original builds the empty name in a stack temporary
(`xor eax,eax; mov [rsp+0x20],rax; mov [rsp+0x28],rax; movups xmm0,[rsp+0x20]`, frame 0x30) between the two reads;
ours zeroes xmm0 directly. Tried: a named empty StringView before the second read (221), by-reference constructor,
a StringView with a user constructor (230+).
