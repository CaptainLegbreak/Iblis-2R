
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:39:43

# 0x1403869E0 (2r-l7c7)
Quest record 35 (skip if state 0): if the player's room is quest 31's room (quest+0x28) or in that room's adjacent
list (room+0x00 list, room+0x40 count, unsigned compare), set states 1 and 13; returns 0.
candidate.cpp is equal except one scheduling detail in the adjacency loop: retail loads the list pointer
(`mov r9,[r9]`) before `test edx,edx`, ours after it (7 bytes differ at +0x81, same length).
Tried: for/while/do-while, int and unsigned index, operands swapped, the list or count or both in locals
first (locals make it 10 bytes longer), and an out-parameter getter for list and count.
