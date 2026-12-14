
## 2r-8hy5 (claude), 2026-12-14 00:00:48

0x140174180: finds the entry whose id equals the selected id (0x20-byte entries), stores it as current and calls 0x140173700. Ours is 111 bytes vs 115: the original loads the count with a qword load into r8 and keeps the result index in r10d separate from the loop index; tried a 64-bit count global and a separate index variable.
