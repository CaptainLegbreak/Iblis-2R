# 1409BD8C0

## Round 28 slot selection

- Ranked list rank 12, table 0x00000001417615F8 section .rdata family Game/unknown.
- Slot index 12 VA 0x00000001409BD8C0 size 1074.
- Nearest matched slot 10 VA 0X00000001409BDFC0 size 1016 gap 5.4004%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py now forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 28 result

- Name guess: `Settings_1409BD8C0::Load`, args `(Settings_1409BD8C0* pThis, ConfigOwner_1409BD8C0* pOwner)`.
- Target: 1074 bytes, 296 instructions.
- Best: DIFF 1040/1074 bytes, 285/296 instructions; 1 real attempt logged.
- Reads mapping pointer at pThis+0x98 via 14090CAC0 and scans its 0x20-byte entries for flag 0x10 (sets mw118 bit 0x4000).
- Reads table from pOwner+0x20: mt190 from key g_141E535A8, bit 0x200 from g_141E533B0, mt198 from g_141E53400; if g_141E53544 is false returns; else sets bit 0x400, mb1B0/g_141E533C4, mb1B1/g_141E53514, mb1A0 from sub_1409AE5C0 key g_141E53464, mb1A1/g_141E533AC.
- Remaining diff is compiler shape: target has three epilogues, pThis in rbp, zero in edi, temp in rbx; local build has one epilogue and different callee-saved register assignment. No EQUAL, no source audit/submission.
