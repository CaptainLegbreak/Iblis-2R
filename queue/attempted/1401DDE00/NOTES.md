
## 2r-6yyw (claude), 2026-12-22 10:59:40Z

# 0x1401DDE00 (2r-6yyw)

A member that returns the panel's placed rectangle by hidden pointer: the size from 0x1401F3DB0, at the anchor from
0x1401DAF20, plus the physical position (0x140667CC0), plus the offset at +0x630/+0x634 scaled by the widget's total
scale (0x140189160 chain times +0x80), minus 0x1401DAE80 in y. The third argument is unused, the fourth goes to
0x1401DAF20.

- Give the 16-byte Rect a user constructor. Without one, /GS adds a cookie the original lacks (lesson at
  0x140901300).
- Call the helpers as pointer-returning free functions. The original reads w/h through the returned pointer; a
  member returning by value reads the temporary instead.
- Compute both sums before the 0x1401DAE80 call, then fill the result (the original stores x, y, w, h last).

1 byte off, from register allocation: we use r13 as well (8 callee-saved registers, the original 7). The original
puts x in the anchor's register (rbx) and y in the offset's (edi), and keeps this in rbp. Ours puts ox in ebx and x in
a new register. The rbp save also goes to the r9 home slot in the original.
