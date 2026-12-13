
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:22:07

# 0x1404355E0 (2r-l7c7)
Record 27: states 0/1 clear, quest 24 nInitNo 2 -> state 5 if quest byte 0x3C == 1 else state 2; nInitNo 3 -> state 3.
Retail branches (`cmp byte [rax+0x3c],1; jne`) with a separate epilogue for each store; every form here turns the
5-or-2 choice into a cmov of the two masks (180 bytes), or with a switch 188 bytes. Probably PGO layout (PGO keeps
predictable branches as branches). Tried if/else, reversed test, early return, switch, int field.
