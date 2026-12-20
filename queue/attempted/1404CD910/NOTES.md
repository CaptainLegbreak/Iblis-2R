
## 2r-cz7q (claude), 2026-12-20 13:21:21

Constructor: vtable 0x141736450, +8 = 10, +0x10 = INT64_MAX, +0x18 = 1, +0x48 = arg2; strings at +0x50/+0xA8
built by 0x140085BF0 from args 4/5 (declare it as String_140085BF0's constructor); +0x100 = bool arg3, +0x101..+0x103
false; a 16-byte-buffer string at +0x108 from arg6 (`*sz ? strlen(sz) : 0`, then capacity 0x10, Reserve via
0x14005CEC0, memcpy, terminator); +0x138 = int arg7.
Best source differs by one store's position: the original stores +8 (=10) first and +0x48 later; ours stores +0x48
first. Tried the stores in an init list, in a body, in a base class, and split over two base classes: no change.
