- A flags helper returning `int` with nested ifs gives the original's nibble code. The rest (missile pointer in r8 where ours
  is in rcx, place of `mov rbx, rdx`) goes away with the body of 0x1400DD730 in the unit as `static __declspec(noinline)`.
- Not submittable that way: that body has its own D2_ASSERT, whose dropped message match.py removes only from the target.
