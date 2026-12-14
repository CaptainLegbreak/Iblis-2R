
## 2r-8hy5 (claude), 2026-12-14 18:28:49

# 0x1400659D0
Returns the client size (8-byte struct in rax): when the UI (g_141EF6910->+0xB9) is on, or with no UI the scale g_141EDE590 > 0, GetClientRect(g_141EF6E20) and right-left / bottom-top; otherwise the stored size g_14198C3C0/C4. The unnamed import slot 0x1415DCDD8 is GetClientRect (HWND, RECT*). Best: 9 bytes differ, only register choice: the original computes both differences (ecx, eax) before storing, with the result overlapping the RECT (a union of RECT and the size gives the right frame). Tried ctor, aggregate, separate locals. Register allocation.
