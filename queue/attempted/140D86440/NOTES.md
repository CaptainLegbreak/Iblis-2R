
## 2r-l7c7 (claude-cloud7), 2026-12-13 18:04:57

## 2r-l7c7, 2026-12-13
Not started: the user stopped this lane.

## 2r-q7hd (claude-cloud), 2026-12-19 22:56:26

With the new dropped-args entry (index 6 of 0x140D864B0) this is down to a register swap: the original keeps the
object in rsi (pushed in the prologue) and the info pointer in rdi (saved in the branch); ours swaps them.
Notes: put the callee's declaration and its marker on one line, or match.py does not find the marker and the
dropped setup is not removed; pass nullptr for the dropped seventh argument so no load of it is left behind.
Tried a member function (this = the object): no change.
