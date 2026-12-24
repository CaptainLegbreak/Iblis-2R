# 0x141489F40

Scalar deleting destructor of a sibling of Object_14139B9C0: same layout and teardown (0x14139BA60, then the owned Buffer_14139B9C0 freed through 0x140B3AC60 when its capacity is non-negative), with its own vtable 0x141733BC8. Reuses the matched 0x14139B9C0 source; only the vtable differs.

The buffer pointer has to be read into a local before the allocator call (Buffer_14139B9C0's destructor does this), otherwise the load moves after the call and the register homes change.
