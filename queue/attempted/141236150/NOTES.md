
## 2r-uct3 (claude), 2026-12-19 20:42:54

# 0x141236150

Protobuf mutable_ getter: sets has-bit 4 and builds a 0x28-byte sub-message through the default allocator (vtable g_1417E2A40, fields zeroed) on first use, returns it.
Structure matches with the class operator new form; the original zeroes each field with immediate stores, our build shares one zero register. Tried initializer list, body stores, base-class split, other field types.
