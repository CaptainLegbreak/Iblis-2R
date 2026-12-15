# 0x141178810

EQUAL. 0x70-byte object from the default allocator. Only dword and qword members, so `return new (GetAllocator()->Allocate(0x70, 0x10)) T;` keeps the object in rcx with `mov rax, rcx` (an if/return form keeps it in rax). Three {begin, end, capacity} arrays at 0x20, 0x38, 0x58 zeroed by their own constructor; n14, n18, n1C, n50 and n10 set in the body in that order (the original merges n14/n18 into one unaligned qword).
