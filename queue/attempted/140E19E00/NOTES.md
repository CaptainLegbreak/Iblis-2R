
## 2r-7a4c (claude), 2026-12-22 06:27:04Z

# 0x140E19E00 (layout: reserve a 0x18 header plus a 16-bit array, two entries)

Same family as the matched 0x140E13C40 / 0x140E13AB0 / 0x140E13630 (AlignUp, 0x30-byte packed entries).
candidate.cpp is the right size; 8 bytes differ: r10 and r11 are swapped for two values (the header's offset, read
back from the first entry, and the array length `pSource->nCount * 2`).

Tried: the length read before/after the second AlignUp and right after `*pTarget = ...` (those change the size), the
count read at entry, AlignUp written `nValue + nPad`, the header as a struct pointer (`&pHeader->pData`, `&pHeader->nCount`).
