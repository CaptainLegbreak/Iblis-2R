
## 2r-uct3 (claude), 2026-12-12 23:55:24

Shape: center of an AABB {min xyz, max xyz}: out.y = (max.y+min.y)*0.5f; out.z = ...; out.x = ...; return out (stores in y, z, x order).
The original loads all six inputs (two through registers, one as a memory operand) before any multiply and stores at the end; here each component is computed and stored in turn. Operator overloads, locals and struct copies did not reproduce the schedule.
