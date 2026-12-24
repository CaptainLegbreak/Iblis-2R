# 14080E7D0

## Round 31 slot selection

- Ranked list rank 25, table 0x0000000141756DC8 section .rdata family Game/unknown.
- Slot index 30 VA 0x000000014080E7D0 size 289.
- Nearest matched slot 29 VA 0X00000001408129D0 size 337 gap 16.609%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 31 pre-build facts and result

- Table 0x141756DC8 slots around 30: matched 1408129D0 (text file saver, nearest), 140807D20 (byte-span reader), 140808170/140808200, etc. Target 14080E7D0 is the matching text loader: it gets stream size/pos, allocates remaining+1 via g_141DE7268 (align 0x10) or 1407E2F70, reads via stream vtable +8, reports "Text loader: Failed reading input stream" via 140806280, null-terminates, calls 14080EAB0(parser) and frees via g_141DE7278 or 1407E3030.
- Guessed name: `sub_000000014080E7D0`. Signature inferred from registers: `bool(void* pUnused, void* p2, void* p3, Stream_14080E7D0* pStream, unsigned int* pFlags)`. Stream vtable methods: +0x30 GetSize (uint64), +0x18 GetPos (uint32), +0x08 Read(stream, buffer, uint32)->uint64. 14080EAB0 takes (dead first arg, pText, nLength, &nOut, p2, p3, pFlags).
- Result: 1 real attempt logged (scratch recorded nothing): DIFF, ours 291/289 bytes, 83/82 instructions. Best source in candidate.cpp/best.cpp.
- Blocker: target's register allocation from LTCG is stream rsi, length rbp, p3 r14, p2 r15, copy rdi, buffer rbx; our unit build with the dead/null first argument uses stream rsi, p3 rbp, length rdi, copy r14, p2 r15, plus a 2-byte `xor ecx,ecx` for the dropped first argument to 14080EAB0 (target omits it because LTCG proves the argument dead). No source order of locals/parameters/helpers changed that pairing; all other logic, byte/mask setup and defaults match. No EQUAL, so no audit, claim or submit.
