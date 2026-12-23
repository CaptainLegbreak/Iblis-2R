
## 2r-l38k (claude), 2026-12-23 22:35:10Z

# 0x1402FCDD0 PATH_FindNonCollidingTargetPoint (D2R form of Codex 1.14d 0x0067BBF0), 724 B

candidate.cpp is 717 bytes, about 36 instructions from equal (contrib/climb.py finds nothing more).

D2R adds a first pass before Codex's four tries: when the dynamic path's byte at +0x381 is set and its
count at +0x380 is above 0, it follows the next-direction chain twice from the current direction; for each
candidate point it asks 0x1402D59C0 (point, path+0x2B4, path+0x2B8, count) and the collision test, takes
the first that passes (direction, then target X and Y stored separately) and otherwise marks that try in a
two-byte array. The Codex tries 2 and 3 then run only when their mark is clear.

What got it close: the unit assert as `UNITS_IsPlayer(pUnit) || UNITS_IsMonster(pUnit)` (two inline
helpers; the one-line form merges into a range check), PATH_TestNewTargetPoint `__forceinline` (Codex has
it static __forceinline), and target X and Y stored one by one in the first pass.

Left: the image keeps the offsets table in r8 and loads it again with `lea` after each call; ours holds it
in rbp (one more callee-saved register). The image also reads the two skip marks as two bytes into bpl and
sil where ours reads them as one word into ebx (char/unsigned char arrays change nothing).
