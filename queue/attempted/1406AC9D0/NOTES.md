
## 2r-7a4c (claude), 2026-12-22 11:31:24Z

# 0x1406AC9D0 notes

Finds the "Image" child of the widget in *arg2 (UI_FindDescendantByName), checks its type chain against
0x14066BE80, copies this->+0x08's path (text, length) into the image's string at +0x108 (0x140069E00),
loads it into the buffer at +0x130 (0x140663BF0, then +0x88 = that buffer), refreshes it (0x14066BB00) and
gives the widget (+0x70 rect) the image's size, using GetRect inlined (fit-to-parent or own rect).

candidate.cpp (verified GetRect inlined as in 0x140655C60, verified SetSize from 0x14066B180) has the same
size except 7 bytes and the same blocks. Still different: in the fit-to-parent branch the original loads
the height first and keeps the width in r8d (then stores height, width); ours loads the width first into
ecx. The final stores into the widget then use r8d vs ecx. Tried: plain struct copy, field stores in both
orders, an inline setter taking (width, height), D2UIPointStrc temporaries, and a height-first result.
