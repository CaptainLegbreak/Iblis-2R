
## 2r-8hy5 (claude), 2026-12-22 19:14:17Z

# 1400A0CD0 near miss: two xmm registers swapped in the scale division (8 bytes)

Automap sprite set-up: for the four 0x58-byte layers in g_141D22920 calls 0x1400A0E50, divides each layer's size
(+0x50) by its reference size (g_1415695B0[i]) and keeps layer 0's scale in g_141DE1180; loads "AUTOMAP/Units" into
the sprite holder g_141D22910 (0x1405F42B0) and stores its first frame's size (0x1405F4570's body for direction 0,
inlined) in g_141DE1170.
What gave the shapes: the scale copied as `*(double*)&g = *(double*)&tScale` (stack slot + movsd); a size pair member
at +0x50 and the reference taken before the layer's size (`const IntPair& tRef = ...; const IntPair& tSize = ...`).
Left (work/1400A0CD0/candidate.cpp): the original converts the width into xmm2 and the height into xmm1, ours the
other way round. Tried without effect: y before x, a Vec2 ctor, named float locals in three orders, a component-wise
operator/, unsigned index, automut (65 mutations).
