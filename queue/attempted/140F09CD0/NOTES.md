
## 2r-l37k (claude), 2026-12-24 08:41:04Z

# 0x140F09CD0 Euler angles to a unit quaternion: stack layout left (2r-l37k)

candidate.cpp has the logic right: 0x140F08D70(index, 0, source, false) gives the angles (a Vector3 with a hand-written
copy constructor, so the halves are read straight through rax as in the image), half angles, sinf/cosf of x, y, z in
the image's order, the four products in the image's operand order, normalize with 0x140F09E70 into a second quat, then
0x140F08F00(this, 0, index, &unit), return this.

Left: the image builds the quaternion in the same stack slot that took the call's return value (temp 0x30 = quat 0x30,
unit 0x40, cookie 0x50, frame 0xC0). Ours keeps three slots (frame 0xD0) and the product scheduling follows from that.
Tried (all in this lane's notes): temp bound to a const ref in an inner block, an inline Halve() taking the temp,
writing the call result over the quat (*(Vector3*)&quat = ...), a Quat constructor from the angles, a FromEuler temp
normalized in the same expression (frame 0xC0 but the GS cookie goes away and the quat packs at 0x3C), by-value
parameter, alignas(16) quat, array unions in both types, normalizing inside FromEuler. None share the slot with the cookie kept.
