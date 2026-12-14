# 0x1413BBD00 message factory
- Alloc(0x58, 0x10) then an inline constructor via placement new: vtable, SSO string Init(), then the other fields in the order 0x38, 0x40, 0x48, 0x30, 0x50 to get the original store order.
