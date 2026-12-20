
## 2r-8hy5 (claude), 2026-12-20 23:24:08

# 1401D9350
Takes node nUsed++ (< 3000) from a pool (flags at +0, 32-byte nodes at +8, count at +0x17708), sets type 1, source,
next = null, position = (source xy * 5 + origin offset xy) * 8 with the offset copied as a 16-byte struct from
origin+0x80 (zero when no origin), sets pool flag 8, appends to the list at +0x10. Same instruction sequence except:
frame 0x20 vs ours 0x10 (the original's offset local is bigger or there is a second local), zero store movups vs
movdqa, the offset's x and y read as two dwords (ours one qword + shr), and r10/r11 swapped. Tried a ternary
(worse) and an inline GetOffset returning the struct (same).
