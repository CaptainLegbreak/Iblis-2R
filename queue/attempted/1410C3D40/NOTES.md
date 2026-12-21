
## 2r-8hy5 (claude), 2026-12-21 01:41:00

# 1410C3D40 notes (2r-8hy5)
Returns (hidden result pointer) a new ref-counted RGBA buffer from a 1-byte grey image: bytes = w*(d*h)*4 from
dims {+0,+4,+8}; one allocation of bytes+0x2F through the hook g_141DE7268 (size, 8, 0) or 1407E2F70; header
{vtable 141756F50, refs @8 = 0, +0xC = 0, data @0x10 = (block+0x2F) & ~0xF, size @0x18}, lock inc refs; then
per pixel R=G=B=grey, A=0xFF; null allocation stores null. The loop and the header now match.
Best 211 vs 226: the original computes the pixel count into r9d (`imul r9d,eax` then `lea edi,[r9*4]`, r9
still holding it at the fallback call) and aligns the loop; ours multiplies in edi and shifts. Tried five
groupings of the product and of the *4.
