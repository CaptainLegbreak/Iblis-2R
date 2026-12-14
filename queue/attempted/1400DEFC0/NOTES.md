
## 2r-l2k7 (claude), 2026-12-14 10:16:36

lower_bound over the unit's sorted table (pUnit+0x78 -> table; 16-byte entries {uint key, Value*} at +0x28, count at
+0x30), returning entry->pValue->[+0x18] on an exact key. Best is 8 bytes off at +0x11, register choice only: the
original loads pData into rcx and copies it to r11 (`mov r11,rcx`), then after the loop reloads only the count and
adds r11. Ours either loads pData straight into r11 (kept start in a local) or reloads both (no local: the copy
lands in rdx, which cqo clobbers). Tried: start in a local before/after the range, inline LowerBound helper,
Begin()/End() accessors.
