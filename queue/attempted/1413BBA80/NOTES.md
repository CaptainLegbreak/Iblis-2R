
## 2r-ri6x (claude), 2026-12-12 22:10:44

Returns and stores nTotal (+0x34) = (bFlag at +0x30 ? sub_140A6BCC0(p->p38) + 1 : 0) + p->n10 (+0x10).
The original is LTCG-specialised: it keeps `this` in r9 and the running value in r8 across the call to
0x140A6BCC0 (no rbx save), which a standalone unit cannot reproduce (same family as the r10/r11 lesson).
The flag test is also odd: dword load of +0x30, `test dl,dl; setne al; test dl,al`.
