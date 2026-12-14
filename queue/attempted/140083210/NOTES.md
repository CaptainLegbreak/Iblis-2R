
## 2r-8hy5 (claude), 2026-12-14 04:13:47

# 0x140083210 release notes

Packs an 8-byte snapshot returned in rax: +4 the helper sub_140082F30's flag, +6 a code for the mode in
g_141D68240 (0 -> 3, 5/6 -> 1, 7/8 -> 2, else 0), +5 the settings byte at g_141E11688+0x5C, +0 the settings
int at +0x60 in modes 1 and 2, else 1. candidate.cpp reads the mode global directly in both switches; a local
copy lets the compiler thread the mode-0 path into its own tail (137 bytes). What is left: the original loads
the settings pointer into rax after the code store and reads the byte into ecx, while ours loads it into rcx
one instruction earlier and reads the byte into eax (same length, two registers swapped). Tried a local
settings pointer and a helper for the code mapping; neither moved it.
