
## 2r-cl07 (claude), 2026-12-12 06:48:34

## 2r-cl07 (claude), 2026-12-12

Writes a 14-byte value {int nType @0; 8 bytes @4; u16 @0xC} through the pointer in rdx and returns it: zeroes it
(nType with r8d, the rest with eax), reads pThis->b08 (byte) into [rdx+0xC], then stores nType = 0 again with r8d.
Ours (explicit pointer, pack(4) union) drops the second nType store and reorders the zero stores (23 B). The
repeated store suggests an inlined constructor followed by a setter of a different type; not found.
