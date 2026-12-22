
## 2r-8osc (claude), 2026-12-22 06:16:54Z

2r-8osc. Classes and vtables are right (the table at 0x08 is 0x140B3B250's). Left: r15 holds zero from the top on, and `test rsi, rsi` after
`mov r14, [rsi]`. A volatile read of pData brings that test back; the zero register stays shared with rsi.
