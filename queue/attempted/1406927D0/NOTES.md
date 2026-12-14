
## 2r-8hy5 (claude), 2026-12-14 11:04:04

# 0x1406927D0
Constructor: base sub_0000000140190540(this), vtable g_0000000141741370, two {3 pointers, bool true} lists at
0x1A0/0x1C0 and an empty string (sub_1404D6310_String layout) at 0x1E0. Same instructions and size; only the
store order differs (the original writes the vtable first and both bool flags after the string pointer, ours
writes the first flag first). PGO store scheduling; tried the flag set in the ctor body.
