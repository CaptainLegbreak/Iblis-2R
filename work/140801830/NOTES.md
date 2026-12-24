# 140801830

## Round 27 slot selection

- Ranked list: slot rank 6 (unique-target selection), table 0x0000000141756170 section .rdata family Game/unknown.
- Slot index 32 VA 0x0X0000000140801830 size 346.
- Nearest matched slot 30 VA 0X0000000140801110 size 339 gap 2.0231%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- If EQUAL, run the source audit before submission: same register set on entry, same byte/mask setup, same default values as the original.

## Round 27 pre-build facts
- Table 0x141756170 matched slots around target: 140801110 Owner path lookup, 140801330 Owner notify by path, 140801020 list add, 140801450 unregister; nearest matched neighbour 140801110 uses shared Ref/Text style and noinline helpers. Function has no name in names.csv; guessed name Dispatcher_140801830::AddListener.
- Table/neighbour patterns: Owner_1408017A0 uses tLock at +0x40 and Listener{pfnCallback, pContext} at +0x48/+0x50; target adds capacity at +0x54 and reuses the grow pattern from 140614100 (Reallocate with g_141DE7260 fallback sub_1407E2E00; free hook g_141DE7278 fallback sub_1407E3030). Target args: rcx=this, rdx=callback pfn, r8=context; it stores {pfn,ctx} locally, appends to pListeners under exclusive lock, then if pfn and existing arg count at +0x30 > 0 calls pfn(ctx, ppArgs[i], 0) for each arg. It compares old count with g_141D38140 before replaying.

## Round 27 result
- Guessed name: Dispatcher_140801830::AddListener (no names.csv name; table matched slots are unnamed).
- Target size: 346 bytes, 100 instructions.
- Best: DIFF, 358/346 bytes, 110/100 instructions (template Values_140801830::Add, source in candidate.cpp/best.cpp).
- 5 real attempts logged: (1) 358 B template Add DIFF; (2) 359 B zeros before Acquire plus tListener assignment DIFF; (3) 360 B direct add without lock guard DIFF; (4) 364 B lock guard plus direct add DIFF; (5) 360 B lock guard plus template Add DIFF.
- Blocker: target saves rbx/rbp/rsi/rdi + r12/r14/r15 and has one shared ReleaseSRWLockExclusive block; target keeps this in r14, loop index/zero in rbp, old count in edi, newCap in esi, and reloads the added pair through [rsp+20] after the array store. Local builds get a different register assignment and clone the release block, with 12-18 extra bytes. No EQUAL; source audit not applicable and no submission.
