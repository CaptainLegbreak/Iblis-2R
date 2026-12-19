
## 2r-pty9 (claude), 2026-12-19 21:29:18

# 0x1405794B0 (type descriptor getter with a thread-safe static)

Returns a function-local static descriptor (0x98 bytes) built on first use: the two ids from 0x14059B090, an empty
span, size 0xD8, a word pair giving 0x10000 at +0x3C, the empty callback 0x140087430 at +0x50, this getter's own
address at +0x58 and +0x60, and zeroed 16-byte blocks at +0x20, +0x70 and +0x80 (stored with movdqa, so they are
__m128i-typed members here).

Best source is candidate.cpp. With the matcher's PGO layout every instruction byte is equal (270 bytes). What is
left is the unwind information: the original has three chained .pdata entries (0..0x3D, 0x3D..0x102, 0x102..0x10E,
split where the initialiser saves and restores rbx), and a unit compiled on its own gives one entry for the whole
function. tools/pgo.py moves the initialiser inline but does not split the unwind entries, so no source can pass
this until the matcher reproduces that split (a tooling change, not a source one).

The same shape (same size and the same three-entry chain) is in 0x140579A00, 0x140629840, 0x140629B70,
0x1406E6540 and 0x1406E6650; 0x140B93870 is the same pattern with its chain at 0x24/0xF9.
