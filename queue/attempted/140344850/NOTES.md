
## 2r-n5kt (claude), 2026-12-22 18:27:53Z

First draft, all calls and structures in place. Layout to reach: item id at rsp+50, the 16-byte reference at +58, the 0x120-byte
record at +70, then the packet copy and the 16-byte result sharing one slot above it (+190), then the cookie; ours puts the
packet and result below the record, and so has no rbp frame. The original also reads the packet's id back from the copy in
memory. No effect: scopes, a union, char arrays in the structs, memcpy, inline helpers.
