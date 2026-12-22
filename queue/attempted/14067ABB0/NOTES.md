
## 2r-7a4c (claude), 2026-12-22 13:12:23Z

# 0x14067ABB0 notes

Scrolls a window's panel: if the window has panels (+0x170) and the delta is non-zero, subtracts it from the panel's scroll x (+0x50, y +0x54 rewritten), refreshes the panel (0x1406B4830), takes a margin = window +0xA40 times a UI scale (0x141EF6910: optional source at +0x30 through 0x140189160, times +0x80, else 1.0), then clamps panel +0x60 to [margin, screenH(0x1400658B0) - max(+0x78, +0x68) - margin] and +0x64 to [margin, screenW(0x140065940) - 2*margin - +0x7C - +0x6C + margin] with std::clamp, mirrors them into +0x70 and +0x74 (+0x6C added), and calls 0x14067AB10.

Why released: after the call to 0x140189160 the original multiplies by [rax+0x80] with rax still holding the scale object loaded before the call, as if the link knew the callee keeps rax. A compiled call cannot assume that, so the scale block cannot match. best.cpp has the rest of the shape.
