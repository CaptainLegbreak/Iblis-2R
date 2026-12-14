
## 2r-8hy5 (claude), 2026-12-14 00:06:12

0x14095B950: mip extent of a surface: base width/height (+0x08/+0x0C) times the target height (high half of the 8-byte record at r8) over 2160.0f, shifted right by *level (5th argument) and kept at least 1; depth 1, returned through rdx. Ours is 107 bytes vs 115: the original copies the level through r9 into ecx, stores the depth as an immediate and rematerialises the 1 for each max. Tried value orders, an inline Max and separate int locals.
