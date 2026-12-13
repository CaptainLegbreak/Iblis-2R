
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 16:13:00

# 0x140D5E730 (lane 2r-l4k9)
If IsActive() (slot 5): calls 0x140D7F250(pScene at 0x18, -, 0, 0, 0, &{x,y,z}) and returns result == 0.
Two blockers: (1) rdx (arg 2 of 0x140D7F250) is never set at any of its 6 call sites (140D58B20, 140D5E3A0,
140D5E4D0, 140D5E600, 140D5E730, 140D5E860): a dropped-args entry for 0x140D7F250 arg index 1 would strip our xor edx,edx,
but it needs the owner's yes. (2) our build adds a /GS cookie for the 12-byte Vec3 local (161 vs 125); the original has none.
