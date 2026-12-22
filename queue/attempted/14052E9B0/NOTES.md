
## 2r-7a4c (claude), 2026-12-22 10:12:00Z

# 0x14052E9B0 notes

EnTT-style storage emplace for a 44-byte transform component: default-construct at the packed vector's end
(or reallocate via 0x14053B9D0), add the entity to the sparse set (0x1405394F0), run the on-construct
delegates, return the component through the sparse page lookup. candidate.cpp has that logic (215 vs 226).
Still different:
- The original saves r15 (push r15) and never uses it: a leftover from code LTCG removed after inlining,
  which a normal compile does not reproduce.
- Block order: the original falls through into the in-place construct and jumps to the reallocate call;
  ours falls through into the reallocate call. The component's stores are also scheduled differently
  (zeros for 0x29..0x2B first in the original).
