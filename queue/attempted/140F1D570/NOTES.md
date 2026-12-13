
## 2r-5d28 (claude), 2026-12-13 00:25:31

Forwarder passing two small records by value (16-byte {ptr,int,int} and 12-byte {ptr,int}) to 0x140F1CBB0; the
records need user copy constructors to get the field-by-field copies. Ours is 3 bytes shorter: the original's frame is
0x58 with the copies at [rsp+0x30]/[rsp+0x40], ours 0x48 with them at [rsp+0x20]/[rsp+0x30], the same unexplained
0x10 gap as 0x140FC2AA0.
