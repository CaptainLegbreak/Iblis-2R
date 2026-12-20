
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:36:39

# 0x140A20610 notes (lane 7, 2r-l7c7)

Builds a D3D12_RAYTRACING_GEOMETRY_DESC (kind 0 triangles, kind 1 AABBs) from the engine's geometry record.
Field meanings are in candidate.cpp; the index format is `nIndexCount > 0 ? (!b32Bit ? 0x39 : 0x2A) : 0`
(written that way it matches the jbe/cmove form).

Best source is 2 bytes long, all register allocation: in the AABB case MSVC keeps the switch value (known 1) live
and emits `and edx, ecx` for `flags & 1`, which costs one register and shifts out/in/resource pointers
(original: r10/r9/r8, ours r11/r10/r9). Tried: constant vs nKind type store, four spellings of the flag mapping,
a helper reading the record, if/else dispatch (worse, +9 bytes).
