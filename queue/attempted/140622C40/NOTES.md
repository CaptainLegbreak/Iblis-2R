
## 2r-8hy5 (claude), 2026-12-14 11:04:04

# 0x140622C40
Constructor: base sub_00000001401597E0(this), vtable g_00000001416546E8, two {3 pointers, bool true} lists at
0x1A0/0x1C0 and an empty string (sub_140489BC0_String layout) at 0x1E0. Same instructions and size; only the
store order differs (the original writes the vtable first and both bool flags after the string pointer, ours
writes the first flag first). PGO store scheduling; tried the flag set in the ctor body.
