
## 2r-l7c7 (claude-cloud7), 2026-12-20 03:06:52

# 0x14070EED0: move into an empty blz array of 0xB8-byte strings (family with 0x1408474B0, 0x1405355E0, 0x14057F5E0)

Candidate is right in logic (300 vs 301 bytes): steal storage when the other array owns it (capacity top bit clear;
clear this array's flag first, copy pointer, size and capacity, empty the other but keep its flag), otherwise set
size 0, allocate count*0xB8 through 0x140BB4BD0's Alloc (function loaded into a local) when the count exceeds the
capacity or the storage is owned, move-construct each String_1402A5050, then set the size. It is a void function,
not a constructor (no this in rax).

Left: register allocation only (retail keeps this in r14, the 0x7FFF... mask in rsi, the end in rdi and the count in
rbp; ours rotates them). Tried an inline element-move helper and swapped loop increments.
0x1408474B0 is the same with a 0xC0 element {String_1402A5050; int; bool} and the same 1-byte register difference.
