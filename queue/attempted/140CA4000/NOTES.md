
## 2r-8osc (claude), 2026-12-23 19:43:00Z

Copies a tile library as it was read into the one the game keeps, asks for the file of the same name and frees what was read.
The source is complete; every instruction is the original's. Left: the first assert (tile +0x54) jumps to the first of the two
assert blocks in the original, to the second in ours. The unit has two guard initialisers out of line, and with two of them the
compiler emits all cold blocks reversed; tools/pgo.py moves only the initialisers. 40 shapes of the loop and the asserts gave the
same order (helpers, else branches, goto, nested ifs, do-while, lambdas, an assert in the loop's condition or increment).
What mattered on the way: the path hash takes its string by value with an undefined move constructor (so it is read through the
constructor's result), returns 64 bits, and 0x1402C2400 is defined in the unit; the allocator's static without volatile puts
`lea rcx, [guard]` before the vtable store; the size is computed before the allocator is fetched; `// iblis: tls:exe`.
