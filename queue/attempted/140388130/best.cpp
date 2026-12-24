// The monster's treasure classes: four per difficulty (normal, champion, unique, quest), and the same four again
// for desecrated areas.
struct TreasureClasses_140388130
{
    unsigned short aNormal[4];              // 0x00
    unsigned short aDesecrated[4];          // 0x08
};

struct Record_1400670E0
{
    char pad00[0xC0];
    TreasureClasses_140388130 aTreasureClass[3];   // 0xC0
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0

struct SuperUniqueTC_140388130
{
    unsigned short nNormal;                 // 0x00
    unsigned short nDesecrated;             // 0x02
};
struct Record_14026CC70
{
    char pad00[0x26];
    SuperUniqueTC_140388130 aTreasureClass[3];   // 0x26
};
Record_14026CC70* sub_000000014026CC70(unsigned char nVersion, int nIndex);   // 0x000000014026CC70

struct D2MonsterDataStrc
{
    char pad00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char pad1C[0x0E];
    short nSuperUniqueId;                   // 0x2A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    short nClassId;                         // 0x04
    char pad06[0x0A];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

struct D2GameStrc
{
    char pad000[0x106];
    unsigned char nVersion;                 // 0x106
};

inline bool HasTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & nFlag);
}

inline unsigned short PickTC(const TreasureClasses_140388130& tClasses, int nType, bool bDesecrated)
{
    if (bDesecrated && tClasses.aDesecrated[nType])
        return tClasses.aDesecrated[nType];
    return tClasses.aNormal[nType];
}

// Picks the treasure class for a monster at a difficulty: its super unique's, or its record's champion, unique or
// normal one by its type (the desecrated one first when asked for and set).
// 0x0000000140388130
unsigned short sub_0000000140388130(D2GameStrc* pGame, D2UnitStrc* pMonster, int nDifficulty, bool bDesecrated)
{
    long long nIndex = nDifficulty;
    Record_1400670E0* pRecord;
    if (pMonster)
        pRecord = sub_00000001400670E0(pGame->nVersion, pMonster->nClassId);
    else
        pRecord = sub_00000001400670E0(pGame->nVersion, -1);
    if (HasTypeFlag(pMonster, 2) && pMonster->pMonsterData->nSuperUniqueId != -1)
    {
        Record_14026CC70* pSuperUnique = sub_000000014026CC70(pGame->nVersion, pMonster->pMonsterData->nSuperUniqueId);
        if (!pSuperUnique)
            return PickTC(pRecord->aTreasureClass[nIndex], 2, bDesecrated);
        if (bDesecrated && pSuperUnique->aTreasureClass[nIndex].nDesecrated)
            return pSuperUnique->aTreasureClass[nIndex].nDesecrated;
        return pSuperUnique->aTreasureClass[nIndex].nNormal;
    }
    if (HasTypeFlag(pMonster, 0x200))
        return pRecord->aTreasureClass[nIndex].aDesecrated[3];
    if (HasTypeFlag(pMonster, 4))
        return PickTC(pRecord->aTreasureClass[nIndex], 1, bDesecrated);
    if (HasTypeFlag(pMonster, 8))
        return PickTC(pRecord->aTreasureClass[nIndex], 2, bDesecrated);
    return PickTC(pRecord->aTreasureClass[nIndex], 0, bDesecrated);
}
