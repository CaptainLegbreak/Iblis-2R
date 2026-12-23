
## 2r-l31k (claude), 2026-12-23 23:04:10Z

0x1401B0F50 (two-pool view each, 469 B): candidate.cpp is the closest natural source (30 instruction diffs, same shape).
It is an entt-style view: pools at +0 (components 0x80 B) and +8 (0xD0 B), the smallest pool at +0x18; for whichever
pool is the smallest it walks the packed handles from the end, checks the other pool's sparse slot
((slot & 0xFFFFF) != 0xFFFFF) and calls 0x1401B3150(&func, entity, &a, &b). The function object is copied by value
into each branch and its flag at +8 cleared at the end; making it 0x28 bytes gives the original's 0x50 frame.
What differs: the original loads the sparse slot twice (once for the null check, once for the index) and keeps the
entity in r11 with a copy in edx; ours loads once and copies, which also changes which saves go to home slots.
Tried: pointer-returning find, separate Contains/Index helpers, a bitfield slot, an enum class entity, a null check on
the smallest-pool pointer; asmclimb 300 s only reached the double load through integer address arithmetic.
