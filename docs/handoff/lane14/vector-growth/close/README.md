# Close, not submitted (lane 14, 2026-12-23 00:02 UTC)

- 1407C9090: equal once argument 0 of 0x1407C46A0 (rcx) is on the unused list. Its 2 call sites (1407C9090+0x155, 1407B3350 at 0x140827541) don't set rcx for it, and the body writes rcx before reading it.
- One byte, operands of the address in the last move loop swapped (`lea rcx,[rdi+rbx]`, ours `[rbx+rdi]`): 14068EDA0 14068EFA0 140852740 140852590 140852DD0 1408531A0.
  Tried: every loop form, const references on all locals, destructor, move constructor, allocator and holder forms.
- 14053EE30: one store of 0 to +0x20 after the memset is missing. 1407C97C0: 2 bytes, cl for al in one bool copy. 1407C7740: only alignment padding after the last loop.
- 1405CD8F0: two stack slots swapped and one address operand order. 1407C7120: r9 for rcx in the second move loop. 140898BE0, 1408993D0: two registers swapped. 140847660: eax/ecx.
- 1407C99E0: frame differs, spec is a first try.
- 140177040: only `mov [rsp+0x18],r8` at the start is missing (the unused tag argument stored in its home slot, never read).
- 14068F160: r14 and r15 swapped throughout (needs static body of 0x1405D8500 in the unit, vb15.py); nothing else differs.
- 140547C30: r12 and r13 swapped (new capacity and new size); vb16.py. 1405CC7D0 solved by the same spec: `std::_Destroy_range` written as a loop and `_Destroy` instantiated `__forceinline`.
- 14053EAC0: the 12-byte constant is loaded too early or too late (movsd before the multiply, the last dword after it); everything else equal. By value: tail goes through ecx.
- 140558D50 140559AD0 140558110 140857A70: 4 bytes, `mov r14,rax` and `add r13,rax` swapped. The unused argument's value (null, &tValue, a constant), forms of the slot's address and constant references change nothing.
- 1405959A0 (03:50 UTC Dec 23): with the bodies of 0x140595770, 0x140558FA0 and 0x140562070 in the unit as `static __declspec(noinline)`, everything is equal once the two unused arguments (arg 0 of 0x140595770 and of 0x140558FA0, both already in the table) are taken out, except the padding in front of the three loops: ours is laid out with the `xor ecx, ecx` still there (446 bytes, the original 454). Needs the loop-padding change lane 15 is looking into.
