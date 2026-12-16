# 0x141518580

Scalar deleting destructor of a sibling of Object_14142B700: same layout and teardown (0x14142B7A0, then the owned Buffer_14142B700 freed through 0x140BB4BD0 when its capacity is non-negative), with its own vtable 0x141820688. Reuses the matched 0x14142B700 source; only the vtable differs.

The buffer pointer has to be read into a local before the allocator call (Buffer_14142B700's destructor does this), otherwise the load moves after the call and the register homes change.
