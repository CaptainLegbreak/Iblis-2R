
## 2r-cz7q (claude), 2026-12-20 12:21:02

Protobuf-message vector Resize (element 0x30 B, vtable 0x1417A5818, copy-merge 0x140D74250, range destroy 0x140C95810).
Ported from 0x14006A5D0's best source. Progress: same length as the original now (535 B).
- Don't hoist `pData` into a local at the top (the original reads [rcx] in the shrink branch; that removed a push).
- The default constructor must be written as body assignments with the 8-byte tail first
  (`nCachedSize = 0; nPad2C = 0; pVtbl = ...; p08..p20 = 0;`): that gives the original's store order +0x28, +0, +8...
- Remaining: the copy loop. The original biases the destination pointer by +0x14 (stores at -0xc, -0x14, -4, +4, +0xc,
  dword +0x14 after the call); ours biases by +0x10. Tried copy-ctor init list vs body assignments in three orders,
  three loop forms (++pDest in the for, in the body, pEnd hoisted). No change. Same blocker as the rest of the family
  (0x14006A5D0, 0x14006ABD0, 0x1400A3710, 0x140104940).
