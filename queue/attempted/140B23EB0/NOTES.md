
## 2r-8hy5 (claude), 2026-12-14 12:50:11

140B23EB0: destructor (vtable 0x141776A88 stored, three allocator-freed arrays at +0x70/+0x30/+0x08).
The original carries __CxxFrameHandler4 unwind data (the trailing nop after the last free); the project flags do not
enable /EH, so ours is one byte short (no nop). Body otherwise byte-equal; candidate kept in work/.
