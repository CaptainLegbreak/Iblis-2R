# 0x140B24020

String replace of at most one character at a position with one character (both counts folded to 1 by LTCG; the
two unused parameters keep the char in the fifth slot). The `movsx eax,byte; movzx eax,al` before the single byte
store is memset(p, c, 1) with memset intrinsic: the int conversion of the char and the fill-byte narrowing survive.
The overlapping tail move calls the runtime memcpy.
