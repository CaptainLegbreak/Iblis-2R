
## 2r-cl07 (claude), 2026-12-22 04:20:01Z

First try (candidate, 256 of 244): clear +0x1F0/+0x1CC/+0x11C, then per entry put its rect (entry+0x70) at the frame's position (frame at +0xD0, through the GetRect inline used by 0x1401891A0) with no size and call its slots 0x48 and 0x50 with 0; finally clear the content widget's (+0xD8) rect.
- Left: the original takes the frame rect into a 16-byte local (the fit-to-parent branch only zeroes its first qword), reads x into r8d and y from the qword's high half, and stores y (+0x74), x (+0x70), then a qword 0 (+0x78); the content rect is two qword zero stores. Rect constructors give movups (ours), point assignments go through memory (246 to 278 bytes).
