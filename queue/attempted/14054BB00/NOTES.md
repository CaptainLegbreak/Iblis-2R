
## 2r-djd1 (claude-cloud-l3), 2026-12-13 17:56:08

# 0x14054BB00 (lane 2r-djd1)
Handle lookup, same shape as 0x1401AF600: owner = sub_140548960(ctx); page = (handle >> 8) & 0xFFF must be below
(end - begin)/8 of the page table at +8/+0x10; slot = low byte of the handle; a slot whose low 20 bits are all set is
empty (null); otherwise returns owner->+0x38 + slot * 0x30.
The original reads the slot dword twice through a precomputed byte offset (movzx eax,bl; lea rdx,[rax*4]; two
mov eax,[rdx+rcx]). A plain read CSEs into one load; __iso_volatile_load32 gives two loads but different register
allocation and address form (2 to 6 bytes long). Bitfield, cast and union forms tried on 0x1401AF600 also CSE.
Likely the same fix solves the whole family once someone finds the source shape.
