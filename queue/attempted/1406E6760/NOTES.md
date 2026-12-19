
## 2r-pty9 (claude), 2026-12-19 21:34:24

# 0x1406E6760 (type descriptor getter with a thread-safe static)

Same shape as 0x1405794B0 (see its notes): a function-local static descriptor with the two ids, an empty span, an
element size, the empty callback 0x140087430 and this getter's own address, built on first use.

Best source is candidate.cpp. With the matcher's PGO layout every instruction byte is equal (270 bytes). The only
difference left is the unwind information: the original has three chained .pdata entries (0..0x3D, 0x3D..0x102,
0x102..0x10E, split where the initialiser saves and restores rbx), and a unit compiled on its own gives one. The PGO
layout step in the matcher does not split unwind entries, so this needs a matcher change, not a source change.
