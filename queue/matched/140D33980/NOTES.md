# 0x140D33980

EQUAL. Allocate from the UI allocator (g_141A87F18, slot 1), then a placement-new constructor that calls the base constructor 0x14066E350 and sets the derived vtable and fields.

- Written inline with if/else, the null path shares one epilogue; the placement-new ternary gives the two epilogues.
- The `mov word ptr [rbx+0x178], 0` immediate is two adjacent bools cleared one by one; a 16-bit field shares an `xor eax,eax` with the pointer at 0x170.
