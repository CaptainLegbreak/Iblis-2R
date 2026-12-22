
## 2r-m14k (claude), 2026-12-22 08:35:45Z

Family 0x14103D160..0x141040410 (value-stream reductions, 2r-m14k 2026-12-22): solved shape, byte-equal for
0x14103D230, 0x14103D310, 0x14103D400 (OR) and 0x14103D4B0, 0x14103D5B0, 0x14103D6B0 (AND). Read one of those sources first.
- `if (!nStride) return *pStream->pData;`, then the three running values set in a loop, THEN the end (`End()` = `Begin() + nCount`, inline
  methods), THEN the start read again. Reading the start once before the test, or before the end, gives other registers.
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail handles lanes 8, 4, 0 with a moving mask.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
Left on the four-call versions (min and max of floats: 0x14103D8C0..0x14103E2A0), all with the same residue and the same instruction count:
- the original's frame is 0x10 larger: rcx's and r9's home slots stay empty, rbx/rsi go to rdx's and r8's, the last two saved registers
  into the frame; ours uses all four home slots;
- the uniform arm copies through the saved result pointer (`mov rcx,[rdx]; mov rax,rbp; ..[rbp]`), ours through rcx.
Both look like one object the source keeps in the result pointer's home slot. No effect: explicit out pointer (plain, by reference, in a
struct), extra parameters, a member function, by-value stream, splat by value/reference/union, start values through helpers, fp:fast, C++17.
pgodiag.py (profile build) gives our frame too. Here the three start values are set inside Reduce, after both ends are read.

## 2r-m14k (claude), 2026-12-22 09:11:02Z

Family 0x14103D160..0x141040410 (value-stream reductions, 2r-m14k 2026-12-22): solved shape, byte-equal for
0x14103D230, 0x14103D310, 0x14103D400 (OR) and 0x14103D4B0, 0x14103D5B0, 0x14103D6B0 (AND). Read one of those sources first.
- `if (!nStride) return *pStream->pData;`, then the three running values set in a loop, THEN the end (`End()` = `Begin() + nCount`, inline
  methods), THEN the start read again. Reading the start once before the test, or before the end, gives other registers.
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail handles lanes 8, 4, 0 with a moving mask.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
Left on the four-call versions (min and max of floats: 0x14103D8C0..0x14103E2A0), all with the same residue and the same instruction count:
- the original's frame is 0x10 larger: rcx's and r9's home slots stay empty, rbx/rsi go to rdx's and r8's, the last two saved registers
  into the frame; ours uses all four home slots;
- the uniform arm copies through the saved result pointer (`mov rcx,[rdx]; mov rax,rbp; ..[rbp]`), ours through rcx.
Both look like one object the source keeps in the result pointer's home slot. No effect: explicit out pointer (plain, by reference, in a
struct), extra parameters, a member function, by-value stream, splat by value/reference/union, start values through helpers, fp:fast, C++17.
pgodiag.py (profile build) gives our frame too. Here the three start values are set inside Reduce, after both ends are read.
Also without effect (2026-12-22): the start values as a block built in five ways, the solved callee spliced in, noalias, vectorcall.
