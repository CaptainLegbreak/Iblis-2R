
## 2r-7a4c (claude), 2026-12-22 10:07:29Z

# 0x140C1E0A0 notes

candidate.cpp has the logic, calls and stores right; only the stack layout differs (220 vs 226 bytes).
Original frame is 0x80: the name view, the `const char*` passed by reference to 0x140C20CA0 and the
second view all share rsp+0x20; the id/string pair sits at rsp+0x30..0x60; rsp+0x60..0x70 is unused
(maybe an elided 16-byte object); cookie at rsp+0x70.
Ours always gives the `const char*` its own slot at rsp+0x30 (frame 0x70).
Tried: a single reused view, block-scoped views, temporaries through an inline helper (by reference
and by value), the view passed by value to 0x1404C3C50, a 16-byte larger pair. None put the text
pointer in the view's slot.
