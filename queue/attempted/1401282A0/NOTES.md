
## 2r-lanes0709-esk (esk), 2026-12-19 18:16:07

Complete primary Missile3513/5276 AnimSpeedSteps +Units1683 clamp +GfxUtil2192 MotionD. Four full bodies: first244 lacked two real assertions because equivalent Remaining result proved Unit nonnull; corrected explicit modern record-refresh/speed-read source boundary restores two real asserts365raw/351normalized/native358. Full source actual opaque record calls retained; Version snapshot before switch. Shared speed/clamp post-switch inert. Remaining nullData JE target differs; slow branch lies after common epilogue vs native before clamp, CMOV16 vs32 and early eventUnit snapshot persist. Source no flags/qualifiers/padding. Meaningful corrected351 baseline retained; no helper parity/EQUAL.

## 2r-l31k (claude), 2026-12-23 21:43:42Z

0x1401282A0 (MISSILE_CltDoAnimSpeedSteps): 2 bytes off, both one jump displacement: the two D2_ASSERT(u) blocks of the inlined
record refresh (cases 35 and 8) sit in the other order at the end (original: case 35's first). Fixed on the way: early-return
Remaining/MissileData helpers, speed clamp as `int n = 32767; if (low < 32767) n = low;` (a ternary gives a 16-bit cmov), and the
event local set after the Events() call. Swapping the case order in the source changes nothing. equiv.py refuses (call target).
