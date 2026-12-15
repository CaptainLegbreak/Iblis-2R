# 0x140A044F0

Reads a 10-byte big-endian record (one u16, four s16, like a font 'head' bounding box) from a byte cursor at +0x120, bounds-checked against +0x128, returning 0x14 when short. The reads are inline helpers taking the cursor by reference. For the signed reads, advance first and read `rpData[-2]`/`rpData[-1]`, written `(short)(hi << 8) | lo` as an int: that gives the original's `add rdx,0xa` before the last pair. Reading before advancing keeps p+10 in a spare register.
