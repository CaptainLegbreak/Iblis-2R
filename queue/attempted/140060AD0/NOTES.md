
## 2r-8hy5 (claude), 2026-12-14 18:28:49

# 0x140060AD0
Returns the client size (8-byte struct in rax): when the UI (g_141E076A8->+0xB9) is on, or with no UI the scale g_141DEF328 > 0, GetClientRect(g_141E07BB8) and right-left / bottom-top; otherwise the stored size g_14189D3E0/C4. The unnamed import slot 0x14154EE08 is GetClientRect (HWND, RECT*). Best: 9 bytes differ, only register choice: the original computes both differences (ecx, eax) before storing, with the result overlapping the RECT (a union of RECT and the size gives the right frame). Tried ctor, aggregate, separate locals. Register allocation.
