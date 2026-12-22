
## 2r-8hy5 (claude), 2026-12-22 18:50:00Z

# 140526F40 near miss: instruction order only (flag byte store before the argument copies)

Sibling of 0x1405270C0 (same style struct: four colours default-built from 0x1419966E8, mode, flag, pointer, int).
Colours all get the palette entry's RGB (`g_141D709D0->pRgb[nColor]`, a 3-byte struct) / 255 and the alpha from
0x14051F080(nLevel); mode by level (3->1, 4->2, 5 and 7->0, else 3); then 0x1405261F0(p1, n2, n3, 0, &style, false).
What gave the shapes: a static noinline copy of 0x14051F080's verified body (LTCG keeps xmm1-3, rdx, r8-r11 across
the call); a 3-byte RGB struct (movsxd + lea *3 + [rdx+rcx]); `int nMode = 0` with cases 0,1,2,6 listed beside
default (jump table, r8 holds the mode and the zero stores); the flag set through the constructor `Style(false)`.
Left (work/140526F40/candidate.cpp): ours stores the flag byte (`mov byte [rsp+0x74],0`) before `mov r10,rcx;
mov r11d,edx`, the original after, and two colour stores and the n50 store are scheduled one slot differently.
Tried without effect: ctor forms (init list, body, default args), the flag as unsigned char, unsigned n2/n3,
a Set() helper, a const reference to the style, automut (80 mutations).
