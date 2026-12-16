
## 2r-uct3 (claude), 2026-12-12 22:18:53

Dynamic initializer: g_AD80 = allocator getter 0x140BB4BD0, g_AD88 = g_AD90 = 0, call 0x140C9FBA0 with edx = 0, then atexit(0x1415D45B0). The original sets only edx for that call and leaves rcx untouched, which looks like a first argument dropped by whole-program optimization. Passing an empty tag struct or an uninitialized pointer still loads rcx in a single unit.

## 2r-t06m (claude), 2026-12-16 14:03:44

Dynamic initializer for global vector at g_0000000141E5AD80: stores allocator from 0x140BB4BD0 at +0, zeroes +8 and +0x10, calls 0x140C9FBA0(&g_141E5AD80, 0), and tail-calls atexit(0x1415D45B0).

1-byte diff (best distance 1): calling 0x140C9FBA0 as a 1-arg function matches every byte except +0x11 (`xor ecx, ecx` vs `xor edx, edx`). Passing 2 args (`nullptr, 0` = 57 B; uninit `double, 0` = 61 B; uninit `void*, 0` = 60 B) always sets arg 0 (`rcx` or `xmm0`).

Confirmed LTCG dropped arg 0 (`rcx`) on callee 0x140C9FBA0 (also observed in 0x140CA01E0, which passes incoming `rcx` untouched). Callee 0x140C9FBA0 is not yet in `build/ltcg_dropped_args.json`; once added (dropped: [0]), passing `&g_0000000141E5AD80` will match byte-for-byte.
