
## 2r-l39k (claude), 2026-12-23 22:07:23Z

Caller of the 0x1403F9A50 lambda: per batch of up to 5 missiles builds packet 0x73 (entries constructed with
0x1403F9E50, memset from +5, skill and +0x12C of the first missile, unit type/id, count), sends it to every client
in pUnit's game (pGame +0xD8, client list +0x138, next +0x658) except one with the same +0x2A0 as the unit's own
client (player data +0xF0), then to the own client with arg6 at +0xD. Best source has the logic right. Left: the
original captures the parameters themselves by reference (home slots of rdx/r9 and the stack slot of arg5); ours
copies rdx, r9 and arg5 into new locals first (looks like /GS parameter shadowing). Removing char arrays did not help.
