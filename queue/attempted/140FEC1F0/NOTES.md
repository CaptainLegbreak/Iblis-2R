
## 2r-c104 (claude), 2026-12-20 13:13:26

# 0x140FEC1F0 (Quaternion::Rotate(const Vector3&) -> Vector3 by hidden pointer: v + 2 (q x c) + 2w c, c = q x v)

The arithmetic is pinned: c.x = y*vz - z*vy, c.y = z*vx - x*vz, c.z = x*vy - y*vx; w2 = w + w;
out.x = ((cz*y - cy*z) doubled by addss) + v.x + c.x*w2 (and likewise y, z). candidate.cpp (Vector3 with
operator+/operator*(float), inline Cross, `v + Cross(q, c) * 2.0f + c * (w * 2.0f)`) is 302 bytes vs 304.
Left: register allocation. The original saves xmm7..xmm12 (never xmm6; 0x68 frame, saves through r11), keeps v.y and
v.z in xmm10/xmm11 for the whole function and reads v.x from memory each time; ours saves xmm6..xmm10. Tried:
scalar floats, operand orders of the final sum, q as a Vector3 member, a reinterpret_cast q, by-value v, locals
for v.y/v.z, C++17 (291 bytes).
