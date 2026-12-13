
## 2r-7a4c (claude), 2026-12-13 08:10:43

# Notes

Bounds problem: build/functions.json lists this function as 97 bytes, but its body continues at 0x140CA9051 and ends
at 0x140CA9128 (312 bytes; the loop and the epilogue past +0x61 belong to it). match.py compares 97 bytes, so no source
can be EQUAL until the bounds are fixed. The candidate is a full draft (347 bytes, so still 35 long): find the
"ChronicleTabs" panel, check its widget type chain against 0x140668440, then loop its entries (count +0x558, entries
of 0x20 bytes from +0xB50) for the ChroniclePanelMessage/ToggleChildPanel hashes, and select the one whose target
resolves to this object's id (+0x1A8) through 0x14066A700(panel, i, 0).
