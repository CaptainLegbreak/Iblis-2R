// iblis: std:c++17
struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned short wFlags;                  // +0x1A
    char _unk0x1C[0x30 - 0x1C];
    unsigned int dwFlags30;                 // +0x30
    char _unk0x34[0x74 - 0x34];
    int nOwnerIndex;                        // +0x74
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    unsigned int dwClassId;                 // +0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // +0x10
};

int STATLIST_GetUnitAlignment(int* pKind);   // 0x0000000140255080
// iblis: differs this unit declares it on its own view of the same types

struct Tally_1403D33F0
{
    char _unk0x000[0x2D4];
    int nCount;                             // +0x2D4
};

struct Game_1403D33F0
{
    char _unk0x000[0x1D0];
    Tally_1403D33F0* pTallies[1];           // +0x1D0
};

// Counts a monster once against the tally its +0x74 index picks (unless bit 2 of +0x30 is set, it is already counted
// or 0x140255080 returns 2), then marks it counted with bit 8 of its flags.
// 0x00000001403D33F0
void sub_00000001403D33F0(Game_1403D33F0* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData || !(pMonsterData->dwFlags30 & 2))
    {
        // zero when there is no data, taken from the null pointer itself
        int nIndex = (int)(long long)pMonsterData;
        if (pMonsterData)
            nIndex = pMonsterData->nOwnerIndex;
        Tally_1403D33F0* pTally = pGame->pTallies[nIndex];
        if (pTally)
        {
            // non-original: volatile read, keeps the load before the allocator call where the original has it
            pMonsterData = *(D2MonsterDataStrc* volatile*)&pUnit->pMonsterData;
            if (!(pMonsterData && (pMonsterData->wFlags & 8)) && STATLIST_GetUnitAlignment(&pUnit->dwUnitType) != 2)
                pTally->nCount++;
        }
    }
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->wFlags |= 8;
}
