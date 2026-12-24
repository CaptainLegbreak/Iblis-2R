
## 2r-l37k (claude), 2026-12-24 08:50:35Z

# 0x14068ECE0 widget layout inside the safe screen area: two registers and one store left (2r-l37k)

candidate.cpp: the safe rect from 0x140655F20(0x140655E30()); screen size to +0xBC, position to +0x70; unscaled: scale
1.0 and size = screen; scaled: height 2160, scale = screen height / 2160 kept in a local (the image holds it in xmm2),
width (int)(screen width / scale + 0.5); when !(0x141EDE590 > 0) and the UI is up, width = (rect height * 4 + 2) / 3,
else min(width, 4560) with `>`; centered with -0.5f. Constants read from the image: 2160.0, 0.5, -0.5.

Key facts found:
- The image keeps r9/r10/r11/xmm2 across the GetRect call, so GetRect (0x140667940) is defined in the unit as
  `__declspec(noinline)` with its widget type in an anonymous namespace (lesson at MATCHING_LESSONS 3084), and its first
  level is inlined by hand (GetRectInline). That took it from 0.55 to 0.81.
- The unscaled path goes last: `if (bScaled) {...} else {...}`.
- A `_ReadWriteBarrier()` (non-original) after the position stores keeps the +0xB9 compare after them.

Left: nX and the running width swap r9d/r10d, and the unscaled tail stores the size as one qword where the image stores
eax and `shr rax, 32` (the screen point loaded once from its home-slot temp). Tried for the tail: field stores from the
local, from the member, a Point temporary, the member assigned whole; for the swap: declaration order, no nX local,
a separate offset local.
