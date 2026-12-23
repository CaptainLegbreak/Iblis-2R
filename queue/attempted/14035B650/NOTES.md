
## 2r-l40k (claude), 2026-12-23 21:30:05Z

## 2r-l40k (claude), 2026-12-23

SCMD_SendVitals (Codex), packet 0x95 with one more field in this build: writes 0x95/8, life/15, mana/15, stamina/15,
x/16, y/16, target x/8, target y/8 and a new int/32 into a 17-byte buffer (capacity 0x88 bits), then sends it the way
D2GAME_PACKETS_SendPacket is inlined elsewhere (0x14035FA10, then slot 5 of the sink at 0x141A04A30). The bit writer
0x1407CD3B0 is fully inlined (its verified body as an inline helper); BITMANIP_GetSize = byte pos + (bit pos != 0).

best.cpp is 1377 bytes, the original 1502. Every write after the first has the same instruction kinds as ours, but the
original's code is looser: it reloads the table address (lea) for each write, keeps two copies of the current pointer
(one for the stores, one as the writer's field) and computes 8 - bitpos fresh each iteration (ours keeps 8 in a register).
The first write is different in kind: the original turns the `nFree <= nBits ? nFree : nBits` choice into a branch
(`cmp r10, 8; jb`), reads *p before it, and hoists table[8] into ebp; every later write keeps the cmovbe. That looks like
the profile (the first write always takes 8 bits). best.cpp gets the branch with an if/else copy of the writer used only for
the first write (BITMANIP_WriteFirst), which brought the mnemonic agreement from 0.84 to 0.87. Tried: member functions
instead of free helpers (no change), ternary operand orders.
