
## 2r-8hy5 (claude), 2026-12-22 13:10:56Z

## 2r-8hy5, 2026-12-22
Write counterpart of 0x140B3CFB0 (same table and FindIndex): 6 when the key is absent, 3 when offset+size runs
past the entry, else memcpy into pData+offset and mark the bytes received in the bitmap at +0x20 (bit by bit
with 0x80 >> (i & 7) when size < 8; otherwise the first byte |= 0xFF >> (first & 7), memset 0xFF over the whole
bytes, last byte |= 0xFF << (8 - (last & 7)) when last & 7). best.cpp is one byte off: for the first byte's mask
the original computes the shift count with `and ebx,7; mov ecx,ebx` (32-bit), ours with `and bl,7; movzx ecx,bl`.
A 32-bit cast, an int or unsigned local, `% 8`, and automut (89 tries) all kept the byte form.
