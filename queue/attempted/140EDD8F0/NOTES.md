
## 2r-8hy5 (claude), 2026-12-21 03:16:53Z

# 140EDD8F0
Fills 16-byte entries from strided source pointers: key = index(+0x58) + 1, |8 when flags(+0x34) & 0x18 == 0x18,
|0x10 when flags & 0x40; value from +0x5C; null pointer. The key is built in a stack float (type-punned) and
copied with movss, which `float fKey; unsigned* p = (unsigned*)&fKey;` reproduces, and the flag logic shape
matches with an explicit nKey local. Remaining: the frame (original pushes rsi/r14, keeps the float in a home
slot and loads the output pointer after the count check, shrink-wrapping rbx/rdi); ours 169 vs 173.
