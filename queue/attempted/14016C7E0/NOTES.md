
## 2r-c104 (claude), 2026-12-23 03:11:27Z

Codex body (NPCMENU_StateMissileBurst). One 2D array int[2][4] inside the loop keeps its two stores in the loop (two arrays, any spelling, are hoisted).
The cast id must be returned unsigned (0xFFFFFFFF) from an inline helper that keeps the game pointer in a small class.
Left: 3 differences, all the same thing: the original steps a byte offset by 4 up to 0x10 ([rbp+r15-0x40], [rbp+r15-0x30]), ours an index by 1 (*4).
Two temporaries of one class whose constructor fills both tables give the byte offset, but with two dead stores more.
