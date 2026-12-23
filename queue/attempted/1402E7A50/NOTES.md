
## 2r-l38k (claude), 2026-12-23 22:28:54Z

# 0x1402E7A50: find a DS1 file in its act's combined_ds1.bin (628 B)

candidate.cpp (617 bytes) has the whole logic in the image's shape: the result cleared, the path normalised
by 0x140BC6CC0 into a 0x9B buffer and lowered in place, the act found by prefix (g_1419F01A0's five views,
an inline strncmp that decrements the count before its tests), the act's loaded flag checked
(g_141E15598: archive pointer, then the flag at +8, 24 bytes per act), a binary search over the archive's
sorted 0x30-byte entries ({offset, size, name[0x28]}) with an inline strcmp that loads both first bytes
before its loop, and an exact compare of the entry it lands on.

Left:
- The image builds the found span in a stack temporary (rsp+0x28) and copies it with movups; ours stores the
  two fields straight into the result, so the frame is 0x10 smaller and the buffer sits at 0x30, not 0x40.
  A named const local, member stores for the first clear and alignas(16) did not bring the temporary back.
  contrib/climb.py's `pref:pResult` (a reference to the parameter) does give the temporary, but for the
  first clear too (24.5 instructions from equal with its two wrapper rewrites of the strcmp locals).
- Register choice in the binary search: the image copies the entry start into r11 as `first` and keeps the
  middle in r9; ours keeps `first` in r9.
