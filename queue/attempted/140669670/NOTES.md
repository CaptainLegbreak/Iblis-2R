
## 2r-5d28 (claude), 2026-12-21 22:41:44Z

# 0x140669670

UTF-32 to UTF-16 converter over {cur, end} ranges with a state word (code:24, surrogate:2, partial:2, unused:2, replace:1, advance:1) and flags bit 0 = replace invalid points with U+FFFD by recursing on a one-element source. Unit encoder is sub_140B4FAA0.

best.cpp (bitfield state) is 455 vs 470 bytes; 50 lines differ:
- Retail's second recursive call has no `mov r8, r14`: it relies on sub_140B4FAA0 leaving r8 alone (LTCG interprocedural register use). Not reproducible from one unit; the rest of the size gap is the following alignment nop.
- On a failed recursion retail keeps nSub in edx and builds the state as `movzx ecx, bl; shl ecx,31; or ecx,eax; bts ecx,30`; ours keeps it in ecx and ors into eax.

Fixed on the way: bitfield state (mask forms give `and/or dword ptr [mem]` read-modify-write); setting bReplace before bAdvance gives retail's load/and/or/store.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:27:25Z

# 0x140669670

UTF-32 to UTF-16 converter over {cur, end} ranges with a state word (code:24, surrogate:2, partial:2, unused:2, replace:1, advance:1) and flags bit 0 = replace invalid points with U+FFFD by recursing on a one-element source. Unit encoder is sub_140B4FAA0.

best.cpp (bitfield state) is 455 vs 470 bytes; 50 lines differ:
- Retail's second recursive call has no `mov r8, r14`: it relies on sub_140B4FAA0 leaving r8 alone (LTCG interprocedural register use). Not reproducible from one unit; the rest of the size gap is the following alignment nop.
- On a failed recursion retail keeps nSub in edx and builds the state as `movzx ecx, bl; shl ecx,31; or ecx,eax; bts ecx,30`; ours keeps it in ecx and ors into eax.

Fixed on the way: bitfield state (mask forms give `and/or dword ptr [mem]` read-modify-write); setting bReplace before bAdvance gives retail's load/and/or/store.

## lane 4 (2r-l4k9), 2026-12-22
With the verified encoder 0x140B4FAA0 in an anonymous namespace (noinline), the second recursive call now has no
`mov r8, r14`, as in retail (452 vs 470 B). Left: the recursion result is kept in ecx (retail edx), so the failed-
recursion state is built in eax with `shl ebx,31` instead of `movzx ecx,bl; shl ecx,31`; and retail aligns the main
loop with a nop, ours doesn't. Tried: bAdvance as unsigned char, setting bAdvance before bReplace (442 B), reusing
nResult for the recursion result.
