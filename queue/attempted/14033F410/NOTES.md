
## 2r-oahk (claude), 2026-12-22 11:04:10Z

Twin of 0x14033F330 (same body, last argument 1 instead of 0); solve one and the other follows.
Size is right and 16 bytes differ: the original walks the list with the entry in rcx and its item in rax, ours the other way round.
Solved here and useful for the twin: both packet words loaded before the slot check, by reading them into one local
two-member struct (`struct { nSlot; nValue; } tArgs = { ... }`) first; `return 1` when no entry is found.
Tried without effect on rax/rcx: list walk as inline finder (with and without the D2_ASSERT inside), iterator struct, do/while,
found-pointer with break, item in a local, inline IsFree, the call through an inline helper (pointer, reference, struct), lambda copies, automut depth 1.
