
## 2r-pty9 (claude), 2026-12-13 00:56:11

Reads row g_141D26A50[g_141F64F2C], negates the first int and calls sub_141003820(a, b, abs(n)-1, sign as float). Logic matches; the original copies 8 bytes of the row to the stack with movsd (frame 0x38) and reads the int back from the stack. Plain int pair, a union with a double and a float pair copy all read the row directly (66 to 78 bytes vs 86).
