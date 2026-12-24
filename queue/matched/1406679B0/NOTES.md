# 1406679B0 notes (2r-oahk)
- The function itself is exact once the UTF-8 decoder 0x140B4F5E0 is in the unit as a static noinline function (its register use keeps bFirst in r11b over the call). best.cpp has it that way.
- What is left is the decoder's own body: see queue/attempted/140B4F5E0 (140 of 151 instructions). When that one matches, copy it in here; the same holds for 0x140667790, 0x140131B20, 0x140479320, 0x1404793F0 and 0x140479150.
