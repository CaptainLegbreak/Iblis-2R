# 14150DBB0

## Round 30 slot selection

- Ranked list rank 21, table 0x000000014181F030 section .rdata family Game/unknown.
- Slot index 11 VA 0x000000014150DBB0 size 429.
- Nearest matched slot 13 VA 0X00000001414F7DC0 size 362 gap 15.6177%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 30 facts and result

- Table 0x14181F030 slot 11 is a vtable of mostly tiny matched thunks; nearest matched 1414F7DC0 is a deleting destructor thunk. Callees: 14005CDA0 builds a 32-byte String, 140088E90 is String::MoveFrom, 140BB4BD0 returns allocator (Free at vtable+0x20), 141507120 returns random uint32, 1415071E0 formats 16-byte UUID from four uint32 values. Name guess: `Wrapper_14150DBB0::GetInstallationId` (no names.csv name; InstallationId string).
- Source behavior: initialize output String empty; if service nonnull build key String "InstallationId" (length 14) and call vtable+0x28 ReadValue(key,out); if it returns true return empty string; else fill uuid words [3,2,1,0] from four sub_141507120 calls, format UUID into temporary String, MoveFrom into output, build key again, call vtable+0x20 WriteValue(key,out), and clear output string if WriteValue returns false. Uses String with inline 16-byte buffer and top-bit local flag; destructor frees heap data through allocator Free when non-local.
- Best source in candidate.cpp/best.cpp: wrapper method returning String* with pResult in rdx, pService in r8, String::Init explicit, no default ctor on String so key temporaries are initialized only by 14005CDA0/1415071E0.
- One real run_match.py attempt: DIFF 420/429 bytes, 103/115 instructions. Remaining differences: target keeps pResult in r14 and pService in r15, uses rdi/rsi for bool flags, has guarded first cleanup and an extra stack-frame slot; our compiler uses rdi/rsi for result/service and a smaller prologue. Scratch calls recorded nothing. No claim/submit.
