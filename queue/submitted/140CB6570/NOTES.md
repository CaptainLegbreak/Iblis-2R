# 0x140CB6570

Screen opening: registers the seven handlers in 0x1419D4300 through 0x140089CE0, calls 0x140083290 and 0x1400D4F90, hands the screen to the UI group (0x14065D120) when 0x141EBE4B7 is set, makes sure the shared slots exist (same static initializer as 0x140157A80: 0x1401619A0 plus atexit 0x1415B0A60) and drops one count on them, sets 0x141D6826D, then calls slot 7 of every child whose +0x50 flag is set.

The child range is read before the flag store, as in the original.
