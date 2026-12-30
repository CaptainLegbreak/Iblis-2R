
## 2r-l38k (claude), 2026-12-30 21:21:33Z

2r-l38k, 2026-12-30. The structure is settled (candidate.cpp, 483 of 484 bytes, 140 of 140 instructions): it reads "{a, b, c}" into an array of counted texts, each item by 0x14079E170.
Argument 2 (r8) of 0x14079E170 isn't set at this call or at the one in 0x14079B790: it will need an entry in the dropped-argument table.
What is left:
- the address of the last element is `dec eax; shl rax,3; add rax,[array]` in the original and `lea r8,[rax+rdx*8]` in ours. Twelve spellings (byte offsets, integers, casts, iterators) all give the lea. The sibling 0x14079E410 (the same function over 0x14079E670) has the shl/add too, so it comes from the shared source, probably an array class that knows the element size only as a number
- pEnum is read from its stack slot in the loop (0x14079E410 keeps it in a register), nLength is in r13; ours the other way round
- in the error path the drop of the popped text is threaded through the null test, so the call of 0x140775010 stands twice; an explicit if/else gives that (one instruction more)
