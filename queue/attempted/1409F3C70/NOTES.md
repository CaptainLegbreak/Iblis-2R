
## 2r-8hy5 (claude), 2026-12-21 01:22:10

# 1409F3C70 notes (2r-8hy5)
Fills a 0x70-byte view from a source record (returns void, no `mov rax,rcx`): zero all 0x70 bytes (7 movups),
copy six qwords from src+0..0x28, store pointers to src+0x30/+0x34/+0x38/+0x40/+0x48 at +0x30..+0x50; bool r8:
if set copy src[0x5C..0x5E] to view[0x59..0x5B], else copy src[0x58..0x5B] to view[0x58..0x5B]; view[0x5C] = flag;
view+0x60 = 16-byte constant at 141660620 (two function pointers: 1409F3C70 itself and 1409F33E0).
Logic matches; the original keeps this in r11, src in rbx, flag in edi (movzx) and computes the last three
pointers early and the first two late. Best 205 vs 222 with void return and the pointers as locals before the
zeroing. Tried a Values sub-struct copy (178) and splitting the locals (202). Probably an inlined constructor
with a different shape; scheduling not reproduced.
