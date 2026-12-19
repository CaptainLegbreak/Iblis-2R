
## 2r-pty9 (claude), 2026-12-19 21:45:05

# Type-erased holder cast (219-byte form): 217 of 219 bytes

Same function shape as 1408BB100 and 1408BB230 (see their notes), with the held type's id built inline
from two calls to the type-id function instead of through a static guard. candidate.cpp is the closest
source found; logic, calls and stack layout agree with the original.

What still differs:
- After the descriptor call the original keeps the descriptor pointer in rcx (`mov rcx,rax`) and shifts
  the id in rax; ours reads the id into rcx and keeps the pointer in rax (3 bytes shorter).
- The zeroed name of the held type is stored with `movdqu` here and `movups` in the original (1 byte).
- The descriptor copy in the base-lookup path is stored with `movaps` here and `movups` in the original.

Also tried here: a by-value IsSame helper for the id compare, user-written copy constructors for the type
record and the name, constructing the held record with the three-argument constructor, and declaring the
held record before the result. None closed the gap; one fix will likely cover the whole family.
