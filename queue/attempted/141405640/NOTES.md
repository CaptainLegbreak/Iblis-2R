
## 2r-twin4 (claude), 2026-12-21 16:42:49Z

# 0x141405640 notes

Same make_shared shape as 0x1413F3A10, with object vtable 0x1417FF078 instead of 0x141791380.
Closest source is 177 bytes vs 178: byte terminator and two qword inline-buffer clears are present, but compiler schedules the object vtable store early at [rcx+0x10] instead of late between the object field clears; same blocker as 0x1413F3A10.
