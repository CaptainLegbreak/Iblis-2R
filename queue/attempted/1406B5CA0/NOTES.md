
## 2r-5d28 (claude), 2026-12-20 00:31:49

# 1406B5CA0 notes

Best: best.cpp, 236 bytes against 262; register use now matches (no saved registers).

- Centres the panel's child (+0x580) inside the panel rect: when +0x588 is set, child y = (panel h - child h) / 2
  keeping child x; otherwise child x = (panel w - child w) / 2 keeping child y. Rects come from the inline
  GetRect (fit-to-parent: parent's size at 0,0, via the real GetRect 0x140667940; else +0x70).
- Key step: everything in an anonymous namespace with GetRect `__declspec(noinline)` and a forceinline call-site
  copy, so MSVC keeps r8-r11 live across the GetRect calls like the original.
- Left: the original tests the child's fit flag separately in each branch (ours hoists one load), reads the
  child's x straight from the child in the vertical non-fit path, and in the horizontal path takes the width
  from the copied rect (`movups; psrldq 8; movd`) and writes the rect back to [rsp+0x20] before a shared tail
  that stores x then y as two dwords. A SetPosition(point) helper or whole-point assignment changed nothing.
