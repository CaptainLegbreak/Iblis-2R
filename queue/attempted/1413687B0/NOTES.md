
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:49:54

# 0x1413687B0 notes (lane 4)

Twin of 0x14136C930 (see its NOTES.md) with a third int argument and the slot-7 thunk sub_140519EA4. Same single
byte off: the first-bucket search exit jumps to the shared `test rdi, rdi` in the original but straight to the
exit in ours. Rotated-loop forms of the first search came out 15 bytes shorter.
