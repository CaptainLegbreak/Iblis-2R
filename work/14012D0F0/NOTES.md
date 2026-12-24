# 14012D0F0

## Round 30 slot selection

- Ranked list rank 24, table 0x0000000141611EF8 section .rdata family Game/unknown.
- Slot index 64 VA 0x000000014012D0F0 size 1129.
- Nearest matched slot 66 VA 0X0000000140119AF0 size 1316 gap 16.5633%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 30 facts before coding

- Table 0x141611EF8 matched slots around target 64: slot 66 140119AF0 (missile default update), slot 67 14011FEA0 (missile path sub-missile), slot 65 14012D560, slot 50 1401210F0, slot 55 140121B40; all D2Client missile client callbacks using Object140128690 and helper style from 1401210F0/14011FEA0.
- Target 14012D0F0 is a D2Client missile client callback with signature `void(Object140128690* u, float delta)`. It asserts u, reads state field +0x34 (`TargetY`), gets `Dynamic(u)` path, finds another missile unit with `sub_14006E4F0(TargetX(u), 3)`, compares state with other's TargetX, uses `Random(&u->seed) % 25` / `% 10` and low bit, sets target Y, checks path owner skill flag 0x1000, path defaults 0x4c=0xf, 0xa0/0xa8=0xf00, writes path targetX/targetY, clears path target+0x70, calls `sub_14026B2A0(path,u,0,1)`, updates elapsed via ceilf(current/40) and tail-calls `sub_1401300B0(u,delta)`.
- Path/motion fields: Motion flags volatile produces target load/and/or/store sequence; HasFlag1000 direct branch matches target test dword [rax+0x14],0x1000.

## Round 30 result

- Guessed name: `sub_000000014012D0F0` (D2Client missile client callback).
- Target size: 1129 bytes, 323 instructions.
- Best source: candidate.cpp/best.cpp, DIFF 1128/1129 bytes, 317/323 instructions. Remaining difference is mostly register allocation: target keeps constant 0 in rbp (save/restore rbp, xor ebp) and uses rsi for a second copy of own path; our build uses xor zeros and lacks those moves. Semantics match; no EQUAL.
- One real run_match.py attempt logged; earlier scratch comparisons recorded nothing. No source audit, claim, or submission.
