
## wider3 (claude), 2026-12-22 10:27:20Z

# 1415824FC common_ftell

Best source uses the CRT __try/__finally pattern: null check with _errno()=0x16 and _invalid_parameter_noinfo() returning -1, then lock call sub_00000001415868F0(file), __try { common_ftell_nolock(file); } __finally { sub_00000001415868FC(file); }.

Exact difference: the original is 84 bytes with the unlock call inline on the normal path and the shared finally thunk at 0x1415acf54 (scope table [0x1582538,0x1582543), handler __C_specific_handler at 0x14156f43c); our build emits a separate fin$0 funclet and reports 101 bytes vs 84. Both open lock/unlock callees 0x1415868F0/0x1415868FC are still unresolved.
