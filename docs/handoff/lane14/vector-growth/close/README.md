# Close, not submitted (lane 14, 2026-12-23 00:02 UTC)

- 14083A250: equal once argument 0 of 0x140835860 (rcx) is on the unused list. Its 2 call sites (14083A250+0x155, 140824450 at 0x140827541) don't set rcx for it, and the body writes rcx before reading it.
- One byte, operands of the address in the last move loop swapped (`lea rcx,[rdi+rbx]`, ours `[rbx+rdi]`): 1406FE9D0 1406FEBD0 1408C3C40 1408C3A90 1408C42D0 1408C46A0.
  Tried: every loop form, const references on all locals, destructor, move constructor, allocator and holder forms.
- 1405AD760: one store of 0 to +0x20 after the memset is missing. 14083A980: 2 bytes, cl for al in one bool copy. 140838900: only alignment padding after the last loop.
- 14063D260: two stack slots swapped and one address operand order. 1408382E0: r9 for rcx in the second move loop. 14090A200, 14090A9F0: two registers swapped. 1408B8B60: eax/ecx.
- 14083ABA0: frame differs, spec is a first try.
- 1401B4990: only `mov [rsp+0x18],r8` at the start is missing (the unused tag argument stored in its home slot, never read).
- 1406FED90: r14 and r15 swapped throughout (needs static body of 0x140647EB0 in the unit, vb15.py); nothing else differs.
- 1405B6700: r12 and r13 swapped (new capacity and new size); vb16.py. 14063C140 solved by the same spec: `std::_Destroy_range` written as a loop and `_Destroy` instantiated `__forceinline`.
- 1405AD3F0: the 12-byte constant is loaded too early or too late (movsd before the multiply, the last dword after it); everything else equal. By value: tail goes through ecx.
- 1405C7900 1405C8680 1405C6CC0 1408C8F70: 4 bytes, `mov r14,rax` and `add r13,rax` swapped. The unused argument's value (null, &tValue, a constant), forms of the slot's address and constant references change nothing.
- 140604870 (03:50 UTC Dec 23): with the bodies of 0x140604640, 0x1405C7B50 and 0x1405D0C20 in the unit as `static __declspec(noinline)`, everything is equal once the two unused arguments (arg 0 of 0x140604640 and of 0x1405C7B50, both already in the table) are taken out, except the padding in front of the three loops: ours is laid out with the `xor ecx, ecx` still there (446 bytes, the original 454). Needs the loop-padding change lane 15 is looking into.
