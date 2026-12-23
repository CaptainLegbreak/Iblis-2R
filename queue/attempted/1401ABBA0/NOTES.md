
## 2r-l31k (claude), 2026-12-23 22:50:38Z

0x1401ABBA0 (ShareGameDataOptIn setter, 448 B): candidate.cpp is 2 bytes off. Everything matches except the key string's
destructor: original loads the allocator vtable into r10 (`mov r10,[rax]; call [r10+0x20]`), ours into r8. The first
destructor (value temp) uses r8 in both. Key length must be written `*g ? sizeof(g)-1 : 0` on the extern array
g_000000014171F610 (gives movzx/neg/sbb/and 0x12) while the Set call keeps the literal. Tried: function-pointer Free,
separate key type, temporary key in one full expression (worse, 41 diffs), asmclimb 240 s (no change). equiv.py refuses
(argument register at the Free call differs).
