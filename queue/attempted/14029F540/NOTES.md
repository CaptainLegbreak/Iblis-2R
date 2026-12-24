
## 2r-l34k (claude), 2026-12-23 21:33:13Z

# 0x14029F540 (objpreset loader)

best.cpp has the whole logic and the same instruction shapes (the two zero fills after InsertGap come out as the two
memsets only when written as int loops over local pointers: a count loop `for (n = assign - first; n > 0; --n)` and a
`for (p = assign; p != last; ++p)`). What is left is the frame: the original is 0x140 and reuses slots (the callback
temporary's slot holds the moved array afterwards, the rows' slot holds InsertGap's result, and pDataTables is spilled
to [rsp+0x40] and reloaded in the loop); ours is 0x150 with separate slots, so registers and offsets differ from the
first call on. Tried: the callback as a by-value temporary (DATATBLS_CompileTxt destroys it, as 0x140203F60 shows),
a block around the rows and the call, an inline helper returning the moved array, placement-constructing the array
after a block. 0x140203F60 (DATATBLS_CompileTxt) takes the callback by value; template for the loaders: 0x1401FABD0,
0x140283050.
