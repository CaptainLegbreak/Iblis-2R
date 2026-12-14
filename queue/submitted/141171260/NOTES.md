# 0x141171260 mutable sub-message accessor
- Sets the has-bit, allocates 0x28 bytes (align 0x10) from the default allocator and runs an inline constructor that stores the vtable and zeroes the fields; the has-bits field is zeroed last in the bytes but writing it last in the constructor body gives that order.
- Placement new needs a local `operator new(unsigned long long, void*)` since no headers are available.
