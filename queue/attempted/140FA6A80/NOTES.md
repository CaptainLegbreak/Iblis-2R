
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:21:24

# 0x140FA6A80 (lane 3, 2r-djd1)

bool (object): if the child at +0x238 is in state 6, position (+0x60, 12 bytes) = 0x140F08D70(0, g_141F64F2C,
&object->+0x1F0, true), returned by value into a local, then 0x140FA7D20(object); returns true.
candidate.cpp is 2 bytes from matching: the 12-byte copy goes through xmm0 in ours, xmm3 in the original. Needs the
named local and a Vector3 with a user constructor (otherwise the copy goes through rax). Tried: dtor, value ctor,
const local, SetPosition helper, array member, out-pointer prototype (adds a /GS cookie).
