
## 2r-7a4c (claude), 2026-12-13 23:32:19

# 0x141536AE0 (copy assignment by copy and swap on a small value)

The value has a payload pointer at +0, an 8-bit signed type tag as a bitfield at +8 and a 1-bit flag at bit 8 of the same word. Copy with sub_141536730 into a temporary, swap tag, pointer and flag, destroy the temporary with sub_1415369E0.

The 0x40 frame needs the temporary to be larger than 16 bytes (an extra pointer at +0x10 reproduces it; the real third field is unknown). Closest: same size, 28 bytes differ only in scheduling: the original loads this->pPayload after the tag swap, ours hoists it before. Tried an inline Swap member, explicit swaps, three pointer swap orders, plain signed char tag.
