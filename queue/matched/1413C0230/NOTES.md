# 0x1413C0230

Factory: allocates 0x70 bytes (align 0x10) from the default allocator and placement-constructs the object: vtable 0x141805778, an empty inline blz string at 0x08, and zeroed fields to 0x68. Built from the matched 0x1413C8B50.

The constructor stores have to be written in the original order (0x38, 0x40, 0x50, 0x58, 0x30, 0x48, 0x4C, 0x68, 0x60); field order gives the stores sorted by offset.
