
## wider3 (claude), 2026-12-22 10:27:20Z

# 141598B78 ungetc

Best source uses the CRT __try/__finally pattern: null check with _errno()=0x16 and _invalid_parameter_noinfo() returning -1, then lock call sub_00000001415868F0(file), __try { _ungetc_nolock(c, file); } __finally { sub_00000001415868FC(file); }.

Exact difference: the original is 88 bytes with the unlock call inline on the normal path and the shared finally thunk at 0x1415ad228 (scope table [0x1598bb8,0x1598bc4), handler __C_specific_handler at 0x14156f43c); our build emits a separate fin$0 funclet and reports 108 bytes vs 88. Both open lock/unlock callees 0x1415868F0/0x1415868FC are still unresolved.
