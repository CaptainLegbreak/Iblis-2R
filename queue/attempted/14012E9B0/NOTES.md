
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:54:54

Class-record lookup (version byte 0x1BD, class id or -1), then sub_140122C10(unit, record skill 0x4E, max(record 0x90, 1), 2, 0); returns 1.
best.cpp (un1) is the same size (125). Differences: the original loads the version byte only on the non-null path
(cl left as is when the unit is null) and keeps the unit in rbx and the constant 1 in rdi; ours swaps them.
Tried: guarded version read (gives xor cl,cl), version into a local first, class id first, explicit if block.
