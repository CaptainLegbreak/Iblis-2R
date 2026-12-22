
## 2r-7a4c (claude), 2026-12-22 06:28:16Z

# 0x140E1CF20
Same as 0x140E19E00 (see its NOTES.md) with a 0x28 header (count at +0x1C, data at +0x20). candidate.cpp is the right size; the same r10/r11 swap (header offset vs array length) is all that is left. Also tried the array entry through an inline AddArray(pThis, &pData, &nCount, n) helper: no change.
