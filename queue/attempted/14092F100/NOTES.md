
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:13:00Z

# 0x14092F100 (lane 2, 2r-s48u, Dec 21)

Member function returning a 12-byte size {w, h, 1} (hidden return pointer in rdx, `this` unused): the base size
(read once as a qword through r8) times the scale (read once through r9) rounded with roundf, converted through a
64-bit cvttss2si (an unsigned cast) then as int to double, times pow(0.5, level + 1) (level through the fifth
argument, a pointer), truncated. candidate.cpp's body is instruction-for-instruction the original's body.

Left: the original has a /GS stack cookie (frame 0x50, cookie at +0x20, xmm6/xmm7 saved at +0x40/+0x30) and ours
has none (frame 0x40). Tried: `#pragma strict_gs_check(on)` with a local struct copy, an int[2] member, a local
int[2] and char[8] buffer, a by-value 8- and 12-byte size, and a returned copy. None draws the cookie. Something in
the original source must keep a buffer-like local alive at the GS decision; find what and this matches.
