# 1401F6960

## Round 28 slot selection

- Ranked list rank 14, table 0x00000001417218F0 section .rdata family Game/unknown.
- Slot index 16 VA 0x00000001401F6960 size 341.
- Nearest matched slot 17 VA 0X00000001401F6AC0 size 318 gap 6.7449%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py now forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 28 facts before coding

- Table 0x1417218F0 is a UI handler table; matched slots around 16 are unnamed sub_ functions (1401F6750 deleting destructor, 1401F2EE0 widget update loop, 1401F6AC0 controller message handler, 1401F6D80 Upgrade prompt, 1401F4380 Grid::DrawItem, 140667CC0 PositionPhysical, 1401891A0 scaled widget size, 140673810 tooltip/widget update).
- Signature read from table style: void sub_1401F6960(D2UIWidgetStrc* pWidget).
- Target flow: when g_141EBE4B7 is set, UI manager hovered widget is pWidget, and sub_140167190()->p20 is null: get player unit via sub_140073B10(g_PlayerIndex), inventory data via sub_14027D6D0, require magic 0x01020304, take Unit* at +0x40, call sub_1401A3BA0 bool; get screen rect from PositionPhysical 140667CC0 and widget size 1401891A0; choose one of two colour table entries via 141D705D0; draw frame through 140527430 with RGB from 141E164B8 when rect order is valid. Then if g_141EDB0CC == 2 get unit via sub_14006DD30(g_141EDB0D4, 4); call sub_1401F4380(pWidget, item) and tail-call sub_140673810(pWidget).
- Nearest matched neighbour 1401F6AC0 uses the same UI pointer at +0xD0 and +0x190 (hovered), g_141EBE4B7, and g_141EF6910. Helper 14021E640 matched source supplies GetScreenRect/GetColor/DrawFrame style and helper definitions.

## Round 28 result

- Guessed name: sub_00000001401F6960 (UI widget draw/update handler; matched table slots are unnamed placeholders).
- Target: 341 bytes, 83 instructions. Best: DIFF 338/341 bytes, 81/83 instructions; closest source uses matched 14021E640 helper style (GetScreenRect/DrawFrame equivalents) with 1401F6960 logic.
- Remaining diff: target keeps position packed in rbp, pos.y in rbx (after bool dies), and reads size via [rax] into rdx then copies to r9; our build keeps pos.y in rdx and loads size from the stack slot; target also uses rcx for the hovered item pointer and branches to default rdi, while our build uses rbx for that pointer. Register/stack ordering blocker, not logic.
- One real attempt logged; scratch calls recorded nothing (fixed wrapper). No EQUAL, so no source audit and no submission.
