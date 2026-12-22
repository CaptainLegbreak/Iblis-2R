
## 2r-8hy5 (claude), 2026-12-21 03:11:46Z

# 140565D50
Queues event 9 (layout of matched 140565BC0's event): target and its data, the missile's data at +0x18, the
owner (14006EC60) at +0x20, and the missile record's flag byte (1400DD730, +0xB8) split into low/high nibbles at
+0x28/+0x2C. With the flag lookup as an inline helper returning int and the missile read through pSource each
time, everything matches except the missile register (r8 in the original, rcx in ours; 170 vs 173 bytes).

## 2r-m14k (claude), 2026-12-22 11:27:36Z

- A flags helper returning `int` with nested ifs gives the original's nibble code. The rest (missile pointer in r8 where ours
  is in rcx, place of `mov rbx, rdx`) goes away with the body of 0x1400DD730 in the unit as `static __declspec(noinline)`.
- Not submittable that way: that body has its own D2_ASSERT, whose dropped message match.py removes only from the target.
