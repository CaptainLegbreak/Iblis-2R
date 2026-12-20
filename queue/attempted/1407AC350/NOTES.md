
## 2r-5d28 (claude), 2026-12-20 00:39:30

# 0x1407AC350 notes (chat 2r-5d28)

Contact manifold reduction to at most four points, all SSE, no calls. Arguments: manifold (four 48-byte
points at +0x00/+0x30/+0x60/+0x90, normal at +0xC0, point count u16 at +0xF6), input points (48 bytes each,
position first), count.

Stages, as best.cpp writes them (2565 B against 2557 B, structure right, codegen differs throughout):
1. A unit direction perpendicular to the normal (select between two perpendiculars by |normal.y| against a
   constant, then normalise with sqrtss/divss). Point with the largest dot along it goes to slot 0.
2. Point with the largest squared distance from slot 0 goes to slot 1; below 0.004305564 the count is 1.
3. Point with the largest |dot(cross(p - p0, p1 - p0), normal)| goes to slot 2; below the epsilon count 2.
4. With 1/area kept on the stack, the three edge areas of each point are scaled, the smallest kept; the
   point with the most negative value goes to slot 3 (count 4) unless area*value is under the epsilon (count 3).

Every search compares value*0.99 against the running best and updates the index with cmov against the old
best: the original compares twice (once for the value, once for the index), which looks like a SIMD
compare-and-select library type (hkVector4Comparison style) rather than a plain if. Loops are unrolled 4x.
The prologue saves rbx/rbp/rsi/rdi and xmm6-9 and xmm15 up front, and xmm10-14 only in the later stages, so
stages 2-4 probably sit in branches the compiler shrink-wraps. Untried: a select-style best/index update,
and the perpendicular built from the original's unpcklps/movlhps order (normal.yx with -x negated).
