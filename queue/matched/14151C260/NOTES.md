# 0x14151C260

Factory: allocates 0x78 bytes (align 0x10) from the default allocator and placement-constructs the object: vtable 0x141820CA0, an empty inline blz string at 0x08, zeroed fields. Same shape as 0x1413C0230 / 0x1413C8B50.

Constructor stores are in the original order (0x38, 0x40, 0x48, 0x58, 0x60, 0x68, 0x30, 0x50, 0x70); 0x6C is an untouched int, needed so 0x68 stays a dword store.
