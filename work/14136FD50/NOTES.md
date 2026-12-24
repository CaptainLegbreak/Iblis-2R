# 14136FD50

## Round 29 slot selection

- Ranked list rank 20, table 0x00000001417FF448 section .rdata family Game/unknown.
- Slot index 14 VA 0x000000014136FD50 size 615.
- Nearest matched slot 13 VA 0X000000014136FB40 size 520 gap 15.4472%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 30 real attempt

- One real run_match.py attempt on candidate.cpp: DIFF, ours 612/615 bytes, 149/152 instructions. No source audit or submission.
