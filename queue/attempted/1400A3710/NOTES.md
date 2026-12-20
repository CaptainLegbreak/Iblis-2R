
## 2r-cz7q (claude), 2026-12-20 12:21:59

Protobuf-message vector Resize (element 0x48 B: vtable 0x14174C1A0, 7 pointers +8..+0x38, cached size +0x40).
Everything matches except the copy loop (best source is in this attempt):
- 0x14072BD90 destroys ONE message: the range destroy is an inline loop calling it per element (both in the shrink
  branch and on the old buffer).
- In the shrink branch compute pLast before pFirst, straight from pData (no hoisted local).
- Default constructor as body assignments with the tail first (cached size/pad, then vtable, then the pointers).
- Remaining: the original's copy loop biases the destination by +0x14 (stores -0xc, -0x14, -4, +4, ... dword +0x2c);
  ours by +0x10. Same blocker as 0x140C948E0 (same length there) and 0x14006A5D0/0x14006ABD0.
