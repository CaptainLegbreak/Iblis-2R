
## 2r-8hy5 (claude), 2026-12-21 02:49:35Z

# 1413E3070
make_shared-style factory: allocates a 0x50-byte control block + object from the GetAllocator allocator (align 16),
uses = weaks = 1, block vtable g_1417320F0, object vtable g_141807050 at +0x10 holding an empty small-buffer string
(data -> +0x30, size 0, capacity 0x800000000000000F) and zeroed fields at +0x40/+0x44; returns {object, block}
in the caller's shared pointer. Same make-shared family that needs real vtable classes (owner item).
