
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 22:48:07Z

Tree lookup by 64-bit key (lower bound, nodes: left +8, right +0x10, key +0x20, value +0x28), copies the value buffer
with 0x140A60160 (open) and calls the callback with (data, (int)size); the copy's destructor frees through
0x140BB4BD0 unless the top bit of +0x10 is set.

Logic and the search loop match. What is left: the original duplicates the destructor into both exits, each a tail
call (`jmp [r8+0x20]`), with the found path testing the capacity in memory (`test [rsp+0x30], rax`) and the
not-found path calling Free(nullptr). MSVC here merges the exits into one destructor with a register phi and `bt`,
and keeps rbx live, so it is 150 to 170 bytes against 181. Tried: bitfield vs mask, early return, return inside the
found branch, reading pData from memory. Probably PGO tail duplication.
