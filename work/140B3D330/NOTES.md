# 140B3D330

## Round 28 slot selection

- Ranked list rank 15, table 0x0000000141778660 section .rdata family Game/unknown.
- Slot index 14 VA 0x0000000140B3D330 size 250.
- Nearest matched slot 13 VA 0X0000000140B3D240 size 233 gap 6.8%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py now forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 28 facts before coding

- Matched slots in table 0x141778660 are unnamed cache/map helpers; nearest matched slot 13 is 140B3D240 `Cache_140B3D240::SetPages`, slot 12 140B3D210 size 48, slot 15 140B3D430 frees map. Style uses struct Cache with 8-byte pad then Map_140B3D650 at +8, Entry_140B3D650 with key 16 bytes, value at +0x10 (nSize), +0x18 (pData), +0x20 (pBits), Emplace returning EmplaceResult {pEntry, bInserted}, and allocator through sub_140B2F0D0 Hooks.
- Target signature from registers: `unsigned char Cache::SetData(const Key& tKey, const unsigned char* pData, unsigned int nSize)` (`rcx` this, `rdx` key, `r8` data, `r9d` size). Return 0 on success, return 9 when an existing entry has a different size.
- New entry computes nBitsBytes=(nSize+7)/8, nTotal=nSize+nBitsBytes, sets nSize at +0x10, allocates nTotal with align 16 and tag g_1415F6C40 through Hooks::Allocate, stores pData at +0x18 and pBits=pData+nSize at +0x20, copies nSize bytes from input, then fills nBitsBytes at pBits with 0xff. Existing entry copies nSize bytes into pEntry->pData.

## Round 28 result

- Guessed name: `Cache_140B3D330::SetData` (table metadata unnamed; nearest matched `Cache_140B3D240::SetPages`). Signature `unsigned char (const Key_140B3D650& tKey, const unsigned char* pData, unsigned int nSize)`.
- Target: 250 bytes, 67 instructions. Best: DIFF, 252/250 bytes, 67/67 instructions; only register assignment differs: target uses rbp for pData and r15 for nBytes (and pushes rbx/rbp/rdi early), while the build uses r15 for pData and rbp for nBytes (pushes rbx/rdi/r15 early). Everything else matches instruction for instruction.
- Attempts: 1 real `run_match.py` attempt logged (252/250 DIFF). Many `--scratch` variants tested (types, const/restrict, branch order, local aliases, free function) and recorded nothing; no EQUAL.
- Blocker: MSVC register allocation of the two long-lived callee-saved values pData and nBytes is swapped; source form did not change the allocation. No claim/submit.

## Round 29 one-attempt retry

- Checked matched neighbours sharing the same code shape: 140B3CEC0 (228 B) and 140B3CFB0 (236 B) both take r8 as a pointer and keep it in rbp (`mov rbp, r8`); nearest matched 140B3D240 keeps its 4th argument in ebp. This confirms the target pairing: r8 pData -> rbp, r9d nSize -> edi, total nBytes -> r15.
- Tried scratch variants changing only declarations, constness, aliases, memcpy casts and local declaration order (all still 252/250 bytes, 67 instructions) plus helper/cstring forms; none changed the compiler allocation to rbp for pData. No size padding or logic change was made.
- One real attempt logged (2nd real try): DIFF, 252/250 bytes, 67/67 instructions. No EQUAL, no claim, no submit.
