# 0x140CDA4D0 (lane 2r-l4k9)
If IsActive() (slot 5): calls 0x140CFAF80(pScene at 0x18, -, 0, 0, 0, &{x,y,z}) and returns result == 0.
Two blockers: (1) rdx (arg 2 of 0x140CFAF80) is never set at any of its 6 call sites (140CD48C0, 140CDA140,
140CDA270, 140CDA3A0, 140CDA4D0, 140CDA600): a dropped-args entry for 0x140CFAF80 arg index 1 would strip our xor edx,edx,
but it needs the owner's yes. (2) our build adds a /GS cookie for the 12-byte Vec3 local (161 vs 125); the original has none.
