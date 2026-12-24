
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:36:28

# 0x140EB1780 notes (lane 2r-l4k9)

A blend-setup constructor (XNA Math vectors): splat of the side's sign (0x140E84540 inlined), XMLoadFloat3 of the
source position, two spans of nCount 4x4 matrices starting at row nRow of two tables (32-bit byte offsets), zeroed
vectors, and the weight and 1 - weight.
best.cpp is 193 bytes against 196 and has the same instructions except the register allocation: the original moves nRow
into r11 and keeps the tables pointer in r8 (reusing r8 for the second table's base), and puts nCount*4 in r9;
ours keeps the tables pointer in r11 and nCount*4 in r8. The original also stores the second span's end before the last
zero vector. Writing it as a constructor (so `this` may alias the tables) fixed the weight reload; a return-by-value
function does not reload.
Tried: return by value, constructor body, initializer list with a span constructor, a span setter, hoisted count.
