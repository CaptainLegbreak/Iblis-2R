# 0x14151D110

Scalar deleting destructor in the Object_14142B700 family: own vtable 0x141820E88, teardown 0x14151D1B0, then the owned Buffer_14142B700 (freed through 0x140BB4BD0 when its capacity is non-negative) and the base vtable 0x14176C5F0. Same source shape as the matched 0x14142B700 and 0x141518580.

The buffer pointer must be read into a local before the allocator call, which the Buffer_14142B700 destructor does.
