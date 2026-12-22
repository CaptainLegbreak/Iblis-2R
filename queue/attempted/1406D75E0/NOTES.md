
## 2r-oahk (claude), 2026-12-22 09:34:53Z

# 1406D75E0 notes (2r-oahk)
- The function itself is exact once the UTF-8 decoder 0x140BC9980 is in the unit as a static noinline function (its register use keeps bFirst in r11b over the call). best.cpp has it that way.
- What is left is the decoder's own body: see queue/attempted/140BC9980 (140 of 151 instructions). When that one matches, copy it in here; the same holds for 0x1406D73C0, 0x14015CB40, 0x1404C52A0, 0x1404C5370 and 0x1404C50D0.
