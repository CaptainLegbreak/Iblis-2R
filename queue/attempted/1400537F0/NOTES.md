
## 2r-uct3 (claude), 2026-12-12 22:18:53

Dynamic initializer: g_AD80 = allocator getter 0x140BB4BD0, g_AD88 = g_AD90 = 0, call 0x140C9FBA0 with edx = 0, then atexit(0x1415D45B0). The original sets only edx for that call and leaves rcx untouched, which looks like a first argument dropped by whole-program optimization. Passing an empty tag struct or an uninitialized pointer still loads rcx in a single unit.
