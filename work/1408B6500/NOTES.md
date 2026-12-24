# 1408B6500

## Round 29 slot selection

- Ranked list rank 19, table 0x0000000141759A60 section .rdata family Game/unknown.
- Slot index 30 VA 0x00000001408B6500 size 471.
- Nearest matched slot 31 VA 0X00000001408B6360 size 410 gap 12.9512%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 29 facts before coding

- Table 0x141759A60 is the Entry vector cluster: slot 31 1408B6360 is RemoveAt on Entry_1408B6360; slot 29/28 helpers 14005F410, slot 32 1408B6300 destroys all entries; nearby 1408BFF60/1408C0090 use the same String move helpers.
- Nearest matched neighbour 1408B6360 defines Entry with three String_1402A5050 (3 x 0xB8) and one Inner_1405A24B0 (0x98) plus four scalars (0x2C0..0x2CC), size 0x2D0, move constructor and destructor FreeText order sText, sName3, sName2, sName.
- Target 1408B6500 takes (this, rdx index, r8 index): builds temp Entry at rsp+0x20 from pBegin[rdx], calls 1408B7210(&pBegin[rdx], &pBegin[r8]) (move assignment), moves the four temp strings into pBegin[r8] with 140088E90, copies four scalars, then destroys temp with the neighbour's FreeText order. Guessed name Owner_1408B6500::SwapAt.

## Round 29 result

- Guessed name: Owner_1408B6500::SwapAt, signature void (Owner*, unsigned long long nFirst, unsigned long long nSecond).
- Target: 471 bytes, 95 instructions.
- Best: 471/471 bytes, 95/95 instructions, DIFF with 79 bytes. Two remaining differences: scalar-copy load/store scheduling around the temp move constructor and after MoveFrom, and the temp destructor check `cmp qword ptr [rbp+0x158],0` is placed before the scalar copies by the target instead of after.
- Implemented with matched neighbour 1408B6360 style (Entry with three String_1402A5050, one Inner_1405A24B0, four scalars; call 1408B7210 for first move assignment; four 140088E90 MoveFrom calls for the reverse; FreeText destructor in neighbour order). Scratch variants changed local aliasing, scalar copy ordering, constructor body vs initializer list, and a nested scalar struct; none reached EQUAL. No claim, submit, or audit done.
