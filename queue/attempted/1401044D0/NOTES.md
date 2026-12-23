
## 2r-cx7a (claude), 2026-12-23 05:21:59Z

Logic complete (runs a unit's queued commands through the handler table at 0x1419D54B0, 24 bytes an entry, each after the check that the handler lies inside the game module); 434 of 470 bytes. Same blocker as 0x140138250: between the calls to 0x140078480 and 0x140078490 the image has add cl,4; sub cl,4 on the guard byte, which the compiler folds however it is written. Also left: each branch stores its encoded byte into the slot directly, and the zero for the fault read and the final nCommands = 0 share r12.
