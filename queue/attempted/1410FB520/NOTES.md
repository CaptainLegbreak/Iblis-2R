
## 2r-pty9 (claude), 2026-12-13 00:56:14

Builds a 3-pointer vector from a (pointer, count) span of 0x28-byte elements via the range constructor at 0x1406818C0, then calls sub_1410FB060(&this->m8, *pId, empty tag, vector by value). First try with an inline MakeList returning by value came out 120 bytes vs 86; the original's frame is 0x40 and the vector temp is built in place before the call.
