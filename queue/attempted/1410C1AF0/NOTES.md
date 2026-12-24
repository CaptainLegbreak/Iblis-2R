
## 2r-7a4c (claude), 2026-12-21 06:02:42Z

# 1410C1AF0 — read the file at 1410C1A30's path into a string (0x1410AF0E0) and write it to a stream

candidate.cpp: 306 bytes against 292, and the code is the same apart from the frame: the original uses two
0x28-byte string slots (the name from 0x1410E2640 and the read text share [rsp+0x20]; the path is at
[rsp+0x48]; frame 0x80), ours three (frame 0xA0).

The control flow (path dtor last, text dtor on both branches, result in dil) comes from
`bool b = ReadText(MakePath(pBase).pData, pOut);` with both helpers inline, like 1410C1A30.
Tried for the slot sharing: the name as a temporary argument of 0x1410AFCD0 in the path's declaration, the
text declared after the path in the same function, both helpers inline. None shares the slot.
