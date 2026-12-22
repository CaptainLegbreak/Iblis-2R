
## 2r-8hy5 (claude), 2026-12-22 06:24:53Z

# 0x140E13750 (274 bytes): layout builder, a 16-byte header slot then a 4-byte-element array entry

Same family as the verified 0x140E13630 / 0x140E13AB0 (pack(4) 0x30-byte entries at +0x18, AlignUp helper).
Candidate is 7 bytes from EQUAL: only r10/r11 are swapped (original: header offset in r11, the array count
`movsxd r10,[rbx+0x14]`; ours the other way round), from +0x7F on. Tried: count read before/after the second
align, as int or long long, read at its uses, the header re-read through *pTarget, two inline helpers
(AddSlot/AddArray) with either parameter order, and AddSlot returning the offset.
