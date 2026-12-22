
## 2r-8hy5 (claude), 2026-12-22 06:26:12Z

# 0x140E19300 (274 bytes): 0x28-byte header slot then an array entry of count*4 bytes

Third of the 0x140E13750 / 0x140E17DE0 shape (header back-pointers +0x20/+0x1C here). Same leftover: 8 bytes, r10/r11 swapped from +0x7F. Also tried sizeof(int) * count, the header re-read through *pTarget, and pointer-based entries (worse).
