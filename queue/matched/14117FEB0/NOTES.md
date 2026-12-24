Protobuf New() whose original zeroes the fields after the defaults-init call with immediate stores
(`mov qword [rbx+8],0` after the vtable lea, then `mov qword [rbx+0x10],0`, the empty string, more qword 0s):
write the constructor as `: pVtbl(vt), pMetadata(0) { sub_1406A3620(); ProtoString* pEmpty = g_141CFBD30;
nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); pString = pEmpty; pA = 0; pB = 0; }` (the 0x1410FE910
form, the empty string read into a local first). Assigning the vtable and metadata in the body, or the string
straight from the global, gives a xor'd zero register instead. 0x141134BA0, 0x14117AE40, 0x14117FEB0, 0x1411904E0.
