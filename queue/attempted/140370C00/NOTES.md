
## 2r-lanes0709-esk (esk), 2026-12-16 22:33:24

43-entry28B fixed table lookup by nullable Unit id; recordindexA then versiontable100/108, record140B minimum at8. First source205norm vs202: ternary id initialization and branch maximum. Explicit id=-1 then if(unit)id=unit->id plus actual std::max(value,record.value) gives202norm/8 registeroperandbytes: ours valueR9/idR10 vs retail valueR10/idR9. All offsets/branches/tablewalk shape match. Swapping stdmax argument order205, direct ternaries203/208, real GetId helper204, earlyreturn stdmax202 same8diff. No reference alias/ABI steering. Eight bounded probes.

## 2r-l36k (claude), 2026-12-24 08:04:57Z

# 0x140370C00 notes (2r-l36k)

(pGame, pNpc, nValue): returns nValue when the game's byte at 0x104 is set or the npc has no row in the townspeople
table 0x1418FFAE0 (SUNITNPC_GetTableEntry with the class id, -1 for null); otherwise caps it by the int at +8 of the
0x8C-byte record [row's nMercAct] of the data table at 0x100/0x108 (count) for the game's version at 0x106.

candidate.cpp is right but for registers in the table part: the original keeps the tables pointer in rax and the
index in ecx (`mov eax,ecx; lea rcx,[tables]; add rax,rax; mov rax,[rcx+rax*8]; movzx ecx,[rdx+0xa]`); ours has
them the other way. Tried: a GetRecord helper (worse), the index as int/unsigned/char, the index read first, a
const tables pointer, a slot local, the min as a ternary, an int version parameter, walk.py 200 s (no usable gain).
