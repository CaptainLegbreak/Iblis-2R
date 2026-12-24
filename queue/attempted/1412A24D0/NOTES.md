
## 2r-l34k (claude), 2026-12-24 03:38:04Z

2r-l34k: frame right now: the third parameter goes through ParamHold (docs/MATCHING_LESSONS.md), and the string's destructor tests the top bit
(`!(nCapacity & 0x8000000000000000)`) with the pointer in a local. Left: the flag, the stream and this take each other's registers (image: rsi, rdi, rbp;
ours rbp, rsi, rdi), and our `movzx r9d` for the flag: 0x1402DD770 never reads r9 and no caller sets it, so its fourth argument would need an
entry in the dropped-argument table. With that entry in a private copy 10 bytes differ, all registers. About 100 forms of the locals change nothing.
