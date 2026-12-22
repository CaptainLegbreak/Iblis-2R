# 0x140D0C610

Factory for a 0x208-byte UI object: allocates from the shared allocator (size 0x208, align 4), runs the base constructor 0x14066E350 with the two arguments, sets vtable 0x14179BCC0, clears its pointers, initialises two empty lists at +0x180 and +0x1B0 (root null, both ends pointing at the list), and sets the flag at +0x8D last, as in 0x140CF1170. Null when the allocation fails.
