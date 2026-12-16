# 0x1406C8B70

Factory: allocates 0xA8 bytes through the global allocator's slot-1 Alloc(size, align 4), runs the base ctor 0x140666EE0(obj, a, b), installs vtable 0x141746C28 and zeroes the four pointers at 0x88..0xA0.

Layout note: the original keeps two epilogues (success falls through, null at the end). 'if (p) { ...; return p; } return 0;' gives that; 'if (p) {...} return p;' merges them and 'if (!p) return p;' puts the null epilogue first.

The allocator global is declared char[] in the verified tree, so it is cast to the allocator struct at the call.
