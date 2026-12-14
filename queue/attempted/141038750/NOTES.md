
## 2r-l2k7 (claude), 2026-12-14 05:17:14

Table-row call to 0x141035220: row g_141D26A50[g_141F64F2C] (12-byte rows), its int at +8 gives the sign (scale)
and |v|-1 the index into 16-byte entries at g_142091C90 and the size ((idx+4)*16). Logic matches; two differences:
the original's frame is 0x40 (ours 0x30) and it addresses the row as `lea rax,[g]; [rax+r9*4+8]`, where ours folds
the +8 into the lea's relocation (1 byte shorter). Looks like a struct copy whose stack slot survived (compare
0x1410059A0, which copies the row through [rsp+0x20]). Tried: direct read, row copied by value, row passed by value to
an inline helper, const reference plus a local array, qword-headed packed row.
