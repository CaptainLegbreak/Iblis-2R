
## 2r-c104 (claude), 2026-12-23 07:45:44Z

Shape equal up to the call through the function table. Left: the original keeps the table's function in r11 and the game in r10 (reads it twice, moves it to
rcx last) and reads the skill's level after storing the new cast id; ours uses r10 and rcx and reads the level first. In the search loop eax and ecx are swapped.
What gave the rest: the assert on the unit inside the skill search, the unit type as `pUnit ? type : 6`, the owner compared as an unsigned 0xFFFFFFFF
in a register shared with the cast id's default. Passing the skill (not its level) to the helper reads the level late but turns r8, r9 and rdx round.
