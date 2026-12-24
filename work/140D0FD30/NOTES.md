# 140D0FD30

## Round 31 slot selection

- Ranked list rank 26, table 0x0000000141795E98 section .rdata family Game/unknown.
- Slot index 9 VA 0x0000000140D0FD30 size 637.
- Nearest matched slot 8 VA 0X0000000140CC3590 size 466 gap 26.8446%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 31 pre-build facts and result

- Matched slots in table 0x1417962E0: slot 8 140CC4810 binds and refreshes the settings panel options; slot 0/1 are 140CC47A0/140CC46F0 UI helpers; slot 23 140D120C0 etc. Nearest matched neighbour 140CC4810 is a settings panel builder; nearby matched 140D11B70 is the settings panel close handler with Owner +0x50 children flag, +0x58 ppChildren, +0x60 nChildren and +0x1a0 modal flag, and 140D12120 finds the settings panel. Guessed name `sub_0000000140D0FD30` (controller settings panel refresh/align handler).
- Target reads UI enabled byte UI+0xb9 / fallback float g_141EDE590, then either calls 140CF3A20 on the found settings panel with pThis+0x1a0, or when UI is off and pThis+0x168 is visible aligns two widgets (+0x168/+0x170) vertically relative to UI+0xd0->+0x190 using PositionPhysical 140667CC0, scaled size 1401891A0 and SetPosition 140667E10. With g_141EBE4B7 set it finds ControllerOverlay/settings panel and either sends localized "ControllerSettingsAcceptAll" via 140670C80 or resets via 140670F90. Then it refreshes active children through vtable +0x10.
- Target size 637 bytes, 154 instructions. Five real attempts: 630/637 (147 ins), 627/637 (148), 613/637 (146), 626/637 (147), 598/637 (139); all DIFF; best distance 1007 at 630/637, 147/154. Scratch variants included explicit out-pointer helper ABI for 1401891A0 and copied matched helper bodies; alignment values now use r10/r11 but pThis/pActive/debug register allocation and stack frame still differ (pThis rdi vs target rsi, no rbp debug save). No EQUAL, no source audit or submission.
