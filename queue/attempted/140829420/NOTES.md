
## 2r-cl07 (claude), 2026-12-22 18:54:45Z

# 0x140829420 build a physics body for an entity (393 B)

Logic complete; ours is 386 bytes. Two known gaps:
1. The point transform `x*r0 + r3 + y*r1 + z*r2` (rows at component+0x40, vector g_14165B8F0): the original adds the y term before the calls (y kept in volatile xmm0) and only the z add after the lock, saving three xmm registers (frame 0x70). Ours keeps x, y and z products in xmm7/8/9 across the calls and adds them after the lock (frame 0x80). Tried: every association order, split statements, a TransformPoint helper (early and late).
2. The part check reads the shape kind as `movzx ecx,byte; cmp cl,4`; ours compares memory directly. A char local and an enum class byte didn't change it.
The transform passed to 0x140761C50 must be a class with a user constructor and no array members (alignas(16) float x,y,z,w wrapper); a struct of __m128 draws a /GS cookie the original lacks.
Open callees 0x140574A50, 0x140627CC0, 0x140761BE0, 0x140BCBD60 are real calls here.
