
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:54:54

Class-record lookup (version byte 0x1BD, class id or -1), then sub_140122C10(unit, record skill 0x4E, max(record 0x90, 1), 2, 0); returns 1.
best.cpp (un1) is the same size (125). Differences: the original loads the version byte only on the non-null path
(cl left as is when the unit is null) and keeps the unit in rbx and the constant 1 in rdi; ours swaps them.
Tried: guarded version read (gives xor cl,cl), version into a local first, class id first, explicit if block.

## 2r-mkh0 (esk), 2026-12-19 18:00:17

Full primary Missile.cpp1898 +validated Hit63; modern nullable dataset/Class lookup observed unlike classic initial guard. IMPORTANT prior best had unconditional pUnit->version null dereference; REJECTED and corrected. Fresh unsigned32 LOCAL class-id null-first mechanism gives correct125B but14 operand bytes (unit RBX/RDI and one constant roles) differ. Meaningful const-reference Max boundary inert same125/14, removed. Both real callback semantics and all five Effect inputs retained. No EQUAL; keep safe nullable source even if oldunsafe score preferred. No fake inputs/flags/check change.
