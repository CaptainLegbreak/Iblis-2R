
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:23:48

# 0x140856810 (destructor)

candidate.cpp is right but for one scheduling choice: the original stores the vptr (g_141759A20) and only then loads the +0x28 pointer into rdi; ours loads +0x28 before the vptr store (same with a real virtual destructor). Everything after matches.

Members, destroyed in reverse order: +0x28 Object_9A2FA0* (sub_140855A40 then the lazy default allocator's Free, pointer kept in rdi), +0x20 Object_88BA30* (deleting destructor sub_14088BA30(p, 1)), +0x10 shared reference {object, RefCount* +0x18} released with the count read into a local first and the weak count tested as `n - 1 == 0`.
