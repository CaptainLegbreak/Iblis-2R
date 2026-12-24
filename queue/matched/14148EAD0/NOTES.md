# 0x14148EAD0

Scalar deleting destructor in the Object_14139B9C0 family: own vtable 0x1417341E8, teardown 0x14148EB70, then the owned Buffer_14139B9C0 (freed through 0x140B3AC60 when its capacity is non-negative) and the base vtable 0x14167F0C8. Same source shape as the matched 0x14139B9C0 and 0x141489F40.

The buffer pointer must be read into a local before the allocator call, which the Buffer_14139B9C0 destructor does.
