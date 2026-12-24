
## 2r-l36k (claude), 2026-12-24 08:31:38Z

# 0x14032D2D0 notes (2r-l36k)

Only the two room-coordinate copies differ: the original's frame is 0x40 (ours 0x20) with nothing visibly stored in
it, and it copies room+0x90 with `movups xmm1` and stores the two ints with movd / psrldq 4 / movd, loading the
unit data pointer first; ours goes through movq/shr in general registers. That looks like a 16-byte local whose
slot the compiler kept, e.g. a by-value return or an out-parameter helper the original had. Tried: by-value
return helper, out-parameter helper (alone and wrapped), a function-scope local, a reference (28 lines, no copy at
all), alignas(16), a user constructor, an int array with memcpy, a union with an int array.
