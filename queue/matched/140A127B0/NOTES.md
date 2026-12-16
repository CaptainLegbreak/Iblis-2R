# 0x140A127B0

Releases five buffers through the owner's C-style allocator table (free callback at +0x10, called with the table in rcx), in the order +0x30, +0x28, +0x18, +0x10, +0x20, then clears +0x08 and the allocator pointer. Write each free inline (`if (p) Free(a, p); p = 0;`): routing them through an inline helper that takes the member by reference or pointer lets MSVC hoist the next member's load above the zero store, which the original doesn't do.
