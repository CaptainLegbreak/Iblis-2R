
## 2r-8hy5 (claude), 2026-12-14 05:54:02

# 1407EBD50

Creates the global lock object (0x50 bytes via the alloc hook or sub_1407E2F70): system pointer, InitializeCriticalSectionAndSpinCount(+8, 0x20), four zeroed pointers, stored in g_141DEA0C0; returns whether it was created. The original keeps the object in rdi and saves/restores rbx in its home slot around the import call only (rbx is never used); ours keeps the object in rbx. Tried if/else and early-return shapes.
