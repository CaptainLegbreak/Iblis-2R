
## 2r-5d28 (claude), 2026-12-21 22:41:44Z

# 0x1406D92A0

UTF-32 to UTF-16 converter over {cur, end} ranges with a state word (code:24, surrogate:2, partial:2, unused:2, replace:1, advance:1) and flags bit 0 = replace invalid points with U+FFFD by recursing on a one-element source. Unit encoder is sub_140BC9E40.

best.cpp (bitfield state) is 455 vs 470 bytes; 50 lines differ:
- Retail's second recursive call has no `mov r8, r14`: it relies on sub_140BC9E40 leaving r8 alone (LTCG interprocedural register use). Not reproducible from one unit; the rest of the size gap is the following alignment nop.
- On a failed recursion retail keeps nSub in edx and builds the state as `movzx ecx, bl; shl ecx,31; or ecx,eax; bts ecx,30`; ours keeps it in ecx and ors into eax.

Fixed on the way: bitfield state (mask forms give `and/or dword ptr [mem]` read-modify-write); setting bReplace before bAdvance gives retail's load/and/or/store.
