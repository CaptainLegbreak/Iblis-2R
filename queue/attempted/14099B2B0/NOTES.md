
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:31:49Z

For each source vector (stream: data, count at +8, stride at +0xC), splits it into direction and length with
0x1408E6770(vector by value, &direction, &length) and writes direction * length to the destination stream.

best.cpp has the right frame, slots and cookie (the vector goes by value, so the 12-byte copy is the call's own
temporary) and is 9 bytes off: one instruction is scheduled differently (the original loads the destination's data
pointer between the z and y loads; ours after). Tried: index forms, operator* by value/reference, a named result,
initialiser form, member order.
