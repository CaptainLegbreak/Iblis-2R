struct MonsterData_140334AA0
{
    char unk0x00[0x30];
    unsigned char nFlags;                   // 0x30
    char unk0x31[0x43];
    int nIndex;                             // 0x74
};

struct Unit_140334AA0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x8];
    MonsterData_140334AA0* pMonsterData;    // 0x10
};

struct Entry_140334AA0
{
    char unk0x00[0x2DC];
    int nCount;                             // 0x2DC
};

int sub_0000000140255080(Unit_140334AA0* pUnit);   // 0x0000000140255080

inline MonsterData_140334AA0* GetMonsterData(Unit_140334AA0* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline int GetMonsterIndex(Unit_140334AA0* pUnit)
{
    MonsterData_140334AA0* pData = GetMonsterData(pUnit);
    return pData ? pData->nIndex : 0;
}

// Drops the count of the entry for the monster's index, unless the monster has flag 2 or the check passes.
// 0x0000000140334AA0
void sub_0000000140334AA0(Entry_140334AA0** ppEntries, Unit_140334AA0* pUnit)
{
    MonsterData_140334AA0* pData = GetMonsterData(pUnit);
    if (pData && (pData->nFlags & 2))
        return;
    Entry_140334AA0* pEntry = ppEntries[GetMonsterIndex(pUnit)];
    if (!sub_0000000140255080(pUnit))
        --pEntry->nCount;
}
