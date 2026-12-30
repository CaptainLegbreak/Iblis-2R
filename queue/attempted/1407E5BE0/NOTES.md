
## 2r-l38k (claude), 2026-12-30 21:06:01Z

Lane 38b: size right (478 bytes), only the order of the stores differs; near source in docs/handoff/lane38b/1407E5BE0.near.cpp.
Five identity matrices copied from 0x1415C3590, a Vec3 zero from 0x141579EB0, the clip-to-texture matrix as four _mm_set_ps
rows, the rest constants. The image loads the Vec3's z before the matrix copies and stores the Vec3 and three of the
matrix's rows ahead of the constants. Closest: tBias in the initialiser list and the constants assigned in the body. Tried
about 120 orders (all in the list, all in the body, nested settings with default arguments by value) and 2,700 permuter tries.
