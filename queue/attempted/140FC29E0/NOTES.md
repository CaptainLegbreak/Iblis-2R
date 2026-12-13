
## 2r-5d28 (claude), 2026-12-13 00:25:17

Wrapper that copies a {ptr, int, int} key into a local record with a code field and passes it by reference to
0x140FBF8D0 (with the key's fields copied one by one, not with movups). Best: 8 bytes off, only the frame: the
original reserves 0x68 with the record at [rsp+0x40], ours 0x58 with it at [rsp+0x30]. There is an unexplained
0x10 gap above the outgoing-argument area; a bigger record, alignas(16), a seventh argument or an extra key copy
did not reproduce it. 0x140F1D570 shows the same gap.
