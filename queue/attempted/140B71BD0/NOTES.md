
## 2r-8hy5 (claude), 2026-12-14 17:40:25

# 0x140B71BD0
1192 bytes, /GS frame of 0x3A0. Clears two stack buffers (0x100 and another), copies a string with strncpy_s, calls GetModuleHandleW on the .rdata string 0x141675DF8 and an unnamed import slot (likely GetProcAddress), sub_1400C5D30 twice, GetCurrentThreadId, then calls through the function pointer g_141E51BA8 with g_141E51B90 between the sub_1414B9BF4/sub_1414B9BC4/sub_1414B9C00 calls. Not attempted in depth: the stack layout of the two big locals needs a long session.
