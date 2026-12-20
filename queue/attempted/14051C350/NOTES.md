
## 2r-9zy1 (claude), 2026-12-20 13:10:30

# 0x14051C350: record of a kind (switch 0..5) with a flat-map lookup for kind 4; "[default_unit]" otherwise

candidate.cpp: cases in the original's block order (0, 4, 1, 2, 3, 5: element sizes 48, 48, 32, 48, 40 at +0x00,
+0x18, +0x30, +0x48, +0xA8); kind 4 checks the index against g_141E14C70 (+0x15C8 count, +0x15C0 records of 0x1C0
bytes, key at +0x80), then find() in the 64-byte sorted entries at +0xD8 (lower bound with the signed /2, a miss
returns the old end, the caller compares with a fresh end()); the value is at +8. 308 bytes, no saved register
(a find() that CSEs end() saves rbx).
Left: register assignment in the lookup: the original loads begin into rcx, then the key (r10d), then the count
(rdx, kept and reloaded after the loop for the caller's end()), first in rcx/last in r8, and aligns the loop with a
6-byte nop; ours loads begin into r8, count, then the key.
