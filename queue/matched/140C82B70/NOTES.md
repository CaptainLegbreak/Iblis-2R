# 0x140C82B70

Sets flag 0x2000 on the owner and returns its object at +0x90, creating it on first use: a 0x28-byte object (vtable 0x141751838) placement-new'd on the lazy default allocator (Allocate(0x28, 0x10)), the null-checked noexcept placement new leaving the member null when the allocation fails. Object and allocator taken from the matched 0x1407575A0. Matched first try.
