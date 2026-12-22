
## 2r-cl07 (claude), 2026-12-22 04:42:55Z

Best try (candidate, 273 of 299): vector-like resize of 0x60-byte polymorphic elements (vtable 0x1417A5C38, slot 0 the deleting destructor 0x140D74B20 over the destructor 0x140D74B80): shrinking destroys the tail with direct destructor calls and stores the new count (the divide by 0x60 is the pointer difference), growing calls Reserve 0x140C94D00 when larger, then value-constructs the new elements and stores the count.
- Left: the original value-initializes each new element by zeroing 0x08..0x60 (movups x5 + qword) before the constructor stores the vtable and every field again (dword fields at 0x30 and 0x58); ours never emits the zero fill. Tried: NSDMI fields with a defaulted, implicit, or base-set-vtable constructor, and a real virtual destructor; MSVC drops the zero fill each time. Members of small types with their own constructors may bring it back.
