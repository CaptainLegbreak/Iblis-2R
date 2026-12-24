
## 2r-8hpw (claude), 2026-12-19 20:50:21

# 0x1405F84D0: place a widget at a screen point

Logic (complete in best.cpp): collect the widget and its ancestors (+0x30) in a 32-entry small vector of pointers
(pData, size, capacity:63 + inline bit:1, raw byte storage, so /GS puts a cookie on the frame), walk it from the
root down: for each widget with a parent, divide the point by the parent's scale (+0x80) and subtract the parent's
size times the widget's anchor (+0x48/+0x4C); for every widget but this one, subtract its own position. Store
roundf of the result in this->tRect.tPosition (+0x70/+0x74). GetRect (0x1405F8000) is inlined for the widget
being walked, and called for parents.

What got closer:
- raw `unsigned char` storage for the inline elements: gives the original's cookie and puts the vector at rsp+0x60
  and the loop variable at rsp+0x40, as in the original;
- the capacity as a bitfield (bt / xor-and-xor writes) and growth written as
  `nGrowth = cap >> 1; if (cap + nGrowth < n) nGrowth = n - cap;` (the original's rbx=1 / cmovae);
- the allocator's Alloc slot read into a register first (function-pointer typedef, as 0x1401F2980 does);
- GetRect defined in the unit as a static noinline function: the original keeps the x coordinate in xmm2 across
  the call (whole-program register knowledge), and only an internal callee lets our compiler do the same. As a
  free function it takes (widget, out) so the registers match the member call.

Still differs: the original spills `this` to rsp+0x20 and keeps the screen-point pointer in r12, saving
rbx/rsi/rdi in the home slots and pushing rbp/r12-r15 (frame 0x1A0); ours keeps `this` in r15, spills the point
pointer, saves through r11 and has a 0x1C0 frame.
