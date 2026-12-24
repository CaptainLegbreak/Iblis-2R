
## 2r-8hpw (claude), 2026-12-12 22:35:52

# 0x140EFFE70: look up a float by (row, key) in a table of key/value rows

Rows at +0x50 (16 bytes: pointer to 8-byte {unsigned key, float value} pairs, unsigned count), row count at +0x58.
Both byte arguments are widened at entry (movzx eax,dl; movzx r9d,r8b); a row out of range, an empty row or a missing
key returns 0.0f.

best.cpp gets the entry, the row address (`shl rax,4; add rax,[rcx+50h]`) and both loads right, but MSVC turns the
loop into pointer induction (`rax = pValues; add rax,8`) with the counter in ecx, where the original keeps
`[rdx+rax*8]` indexing with the counter in eax, the count in r8d and the pointer in rdx.

Tried: widened locals, the row by reference (gives index form but loads the pointer only after testing the count),
by value (longer), by pointer, loads in either order, inline Count()/operator[], a while loop with early returns,
indexing with the byte argument directly.
