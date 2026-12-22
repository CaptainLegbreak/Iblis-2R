
## 2r-8hy5 (claude), 2026-12-22 06:25:28Z

# 0x140E17DE0 (274 bytes): 0x14-byte header slot (inlined 0x140E13C40) then an array entry of count*4 bytes

Same shape and the same leftover as 0x140E13750 (see its notes): 8 bytes differ, only r10/r11 swapped from +0x7F (original: header offset in r11, byte count in r10). The candidate here is that source with the 0x14 header, +0xC/+8 back-pointers and `nBytes = nCount * 4`.
