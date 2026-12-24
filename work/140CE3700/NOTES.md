# 140CE3700

## Round 31 slot selection

- Ranked list rank 29, table 0x00000001417988D8 section .rdata family Game/unknown.
- Slot index 35 VA 0x0000000140CE3700 size 705.
- Nearest matched slot 34 VA 0X0000000140D11670 size 573 gap 18.7234%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 31 facts before coding

- Table 0x1417988D8 matched slots: 0 140CE34F0, 1 140CE3360, 7 14005F330, 8 140CE9B20, 13 140CE2EF0, 20 140D11B70 (WndProc close), 27 140D104F0, 29 140CE8EF0, 30 140CE2E00, 34 nearest matched neighbour 140D11670 (option row widget handler), 42 140D115C0, 43 140D11620, 61 140CE3CA0.
- Nearest neighbour 140D11670 is the option-row generic handler (UI_FindDescendantByName, As<WidgetType>, Row/Setting layout). Target 140CE3700 is the DropdownListWidget-specific row handler: same Row_/Setting_ layout, pRoot bApply at +0x1A1, uses Item string fields at +0x7A0/+0x90E/+0x90F/+0x918 and nMode +0x3598, plus 1406C60D0 string-index lookup, 1406C6170 select, 140069E00 string assign, 1406770C0 panel refresh and 1408241E0 apply callback.
- Structs and style copied from 140D11670 and attempted 140CE3560; matched callees 14005CDA0, 140069E00, 1406C60D0, 1406770C0, 1406C5290; open callee 1406C6170 declared extern.

## Round 31 result

- Guessed name: `sub_0000000140CE3700` (option row dropdown handler).
- Target: 705 bytes, 172 instructions. Best: DIFF, 692/705 bytes, 169/172 instructions on 1 real attempt; scratch variants tried multiple declaration/scoping/helper shapes and all gave 692 bytes.
- Remaining gap: logic and stack layout match, but register allocation differs: target keeps pWidget in rbx, pThis in r14, wanted in rdi, high bit in r13 and saves a dead r15 home slot; this build keeps pWidget in r14, pThis in r15, wanted in rbx and uses r12/rbx/rdi differently; target loop alignment nops also differ.
- No source audit, claim, submit or push (not EQUAL). Files: NOTES.md, candidate.cpp, best.cpp, tries.json, last_compare.json.
