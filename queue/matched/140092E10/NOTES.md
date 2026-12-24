Protobuf-message vector Resize (element 0x48 B: vtable 0x14165F5D0, 7 pointers +8..+0x38, cached size +0x40).
Everything matches except the copy loop (best source is in this attempt):
- 0x1406BC090 destroys ONE message: the range destroy is an inline loop calling it per element (both in the shrink
  branch and on the old buffer).
- In the shrink branch compute pLast before pFirst, straight from pData (no hoisted local).
- Default constructor as body assignments with the tail first (cached size/pad, then vtable, then the pointers).
- Remaining: the original's copy loop biases the destination by +0x14 (stores -0xc, -0x14, -4, +4, ... dword +0x2c);
  ours by +0x10. Same blocker as 0x140C18FB0 (same length there) and 0x140064FA0/0x1400655A0.
