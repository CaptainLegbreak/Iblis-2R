
## 2r-l32k (claude), 2026-12-23 22:00:36Z

# 0x140169EB0 unequip from a body location (chat 2r-l32k)

Shape in best.cpp: body item through grid 0 / g_GridInfo (slot 0..12 unsigned check after the signature), the "to
inventory" arm with a zeroed {x, y} pair in the home slots ([rsp+0x78], one qword store), 0x140286420, message 0x5B with
-1 as its second argument, sound, the 0xDF40/0x13F4 notification; the other arm message 0x51 with the cursor item's id.
Left: registers. Image: flag in rbp (then the player), body location rsi, item rbx; ours flag rbx (then a zero register),
location rbp, item rsi, and the zero register replaces the image's immediates. Tried: struct and plain locals for x/y,
three zero-init forms, parameters through references.
