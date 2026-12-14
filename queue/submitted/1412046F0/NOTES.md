Protobuf New() whose original zeroes the fields after the defaults-init call with immediate stores
(`mov qword [rbx+8],0` after the vtable lea, then `mov qword [rbx+0x10],0`, the empty string, more qword 0s):
write the constructor as `: pVtbl(vt), pMetadata(0) { sub_140713320(); ProtoString* pEmpty = g_141DEAF58;
nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); pString = pEmpty; pA = 0; pB = 0; }` (the 0x141182E30
form, the empty string read into a local first). Assigning the vtable and metadata in the body, or the string
straight from the global, gives a xor'd zero register instead. 0x1411B9260, 0x1411FF680, 0x1412046F0, 0x141214D20.
