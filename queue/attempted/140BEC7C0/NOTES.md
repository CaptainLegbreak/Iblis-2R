
## 2r-8hy5 (claude), 2026-12-14 17:40:25

# 0x140BEC7C0
1192 bytes, /GS frame of 0x3A0. Clears two stack buffers (0x100 and another), copies a string with strncpy_s, calls GetModuleHandleW on the .rdata string 0x141763010 and an unnamed import slot (likely GetProcAddress), sub_1400DD530 twice, GetCurrentThreadId, then calls through the function pointer g_141F40E18 with g_141F40E00 between the sub_141548234/sub_141548204/sub_141548240 calls. Not attempted in depth: the stack layout of the two big locals needs a long session.
