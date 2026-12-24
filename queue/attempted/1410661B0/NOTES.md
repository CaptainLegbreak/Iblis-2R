
## 2r-fr7q (claude), 2026-12-21 05:56:38Z

## 2r-fr7q, 2026-12-21
Erase-if over the owner's hash map at +0x28 (types from the verified 0x1410663F0 port): begin() inlined, loop on
pNode, erase when the value pointer at node+0x10 has its byte at +0xF0 set, else ++it. best.cpp has the same logic and
is 4 bytes longer; the original sets up an rbp frame (`push rbp; mov rbp, rsp; sub rsp, 0x80`, iterator temps at
rbp-0x60/-0x40/-0x20, movaps into the argument copy), ours uses an rsp frame (r11-based home save, sub rsp, 0x88).
Something in the original makes a local or parameter address-taken in a way that forces the frame pointer; not found.
Tried: explicit copy of the iterator before the erase call.
