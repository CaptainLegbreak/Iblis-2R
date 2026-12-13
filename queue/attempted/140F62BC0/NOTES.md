
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:37:03

# 0x140F62BC0

Allocates 0x50 bytes through the hook g_141DE7268 (or 0x1407E2F70) with align 8, runs the base constructor 0x140F62900,
zeroes +0x08, +0x0C, +0x18, +0x38, +0x40, +0x48, +0x10 (int) and +0x14 (short), sets vtable g_1417B0E30, returns it.
With an early null return the only difference left is that our build merges the zero stores at +0x08 and +0x0C into
one qword (106 vs 108 bytes); tried reordering and a float at +0x0C. Adjacent store merging; released.
