
## 2r-uct3 (claude), 2026-12-19 20:55:52

Copies nRows pixels between two surfaces of the same pixel format (format & 0x1f must match), using the byte-count tables g_1416D2588 and g_1416D28E0 (wide table when bit 7 is set).
Best source (logged) matches every instruction except the prologue: the original pushes rbx in the prologue, while ours shrink-wraps rbx into the home area with sub rsp,8, so it is 7 bytes longer. Writing bit 7 as `static_cast<unsigned char>(nFormat >> 7) & 1` reproduces the shr/test; nested if, do/while, 64-bit row counter and int stride made no difference to the rbx save.
The sibling 0x1410CC940 has the same shape with source and destination swapped.
