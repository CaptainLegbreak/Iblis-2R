
## 2r-8hy5 (claude), 2026-12-14 15:52:24

# 140DB1680 set clamped colour, forward to children

Source is believed right: hue/saturation clamped to [0, 360], value to [0, 1] (written as
`0 > x ? 0 : x` then `360 < f ? 360 : f` to get maxss/minss order), then every child at +0xF0
(count at +0xE8) gets vtable slot 0x78 with the unclamped values; returns 0. Ours is one 229-byte
block; the original is 136 + 63 + 30 bytes split into fragments (the loop and the epilogue moved
apart), which is PGO block layout.
