
## 2r-7a4c (claude), 2026-12-22 12:16:57Z

# 0x1407B9C70 notes

EnTT emplace_or_replace for a 0x60-byte component with a default value: gets the pool
(Registry_140173C70::sub_14051F3D0); when the entity is in the sparse set, resets its component to the
default (the two 16-byte constants at 0x141579B70 / 0x141579B80, alternating three times), runs the update
delegates at +0x80..+0x88 with (registry, entity) and returns the component; otherwise tail-calls the
emplace 0x1404E8380(pool, registry, entity).

candidate.cpp has the same size (309) and blocks. Still different (54 bytes):
- the original stores the six vectors with movaps and loads both constants first; every form I tried
  stores with movups: __m128 members, _mm_store_ps, an alignas(16) float4 type, an aggregate
  assignment, and three copies of one 32-byte pair;
- the page index sits in rdx and the page pointer in rcx in the original, the other way round in ours.
