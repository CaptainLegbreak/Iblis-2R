// Sets a monster up as a boss: copies its nine unique mods, marks it unique, stores its boss index, runs the
// setup calls, then sets each type flag the caller asked for (champion, minion, possessed, ghostly, super unique).
struct D2MonsterDataStrc
{
    char unk0x00[0x18];
    unsigned short nBossHcIdx;              // 0x18
    unsigned short nTypeFlag;               // 0x1A
    char unk0x1C[0x20 - 0x1C];
    unsigned char nMonUmod[10];             // 0x20
    unsigned short wUniqueNo;               // 0x2A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

void sub_00000001403D7330(D2UnitStrc* pUnit);   // 0x00000001403D7330
void sub_00000001403D7400(D2UnitStrc* pUnit);   // 0x00000001403D7400
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403DDDD0(D2UnitStrc* unit, int value);   // 0x00000001403DDDD0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403DDD40(D2UnitStrc* pUnit, int nValue);   // 0x00000001403DDD40

// The helpers defined inline have no call here: the link inlined them.
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2MonsterDataStrc* UNITS_GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : nullptr;
    if (!pMonsterData)
    {
        return nullptr;
    }
    return pMonsterData->nMonUmod;

}
inline void MONSTERUNIQUE_CopyUMods(D2UnitStrc* pUnit, const unsigned char* pUMods)
{
    unsigned char* pDest = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pDest)
    {
        return;
    }

    unsigned char* p = pDest;
    for (int i = 0; i < 9; ++i, ++p)
    {
        *p = pUMods[i];
    }
}
inline void MONSTERUNIQUE_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nTypeFlag |= nFlag;
}
inline void MONSTERUNIQUE_SetBossHcIdx(D2UnitStrc* pUnit, unsigned short nIndex)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nBossHcIdx = nIndex;
}
inline void MONSTERUNIQUE_SetUniqueNo(D2UnitStrc* pUnit, unsigned short nUnique)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->wUniqueNo = nUnique;
}

// 0x00000001403DCD50
D2UnitStrc* sub_00000001403DCD50(D2UnitStrc* pUnit, unsigned short nBossHcIdx, unsigned short nTypeFlags, unsigned short nUnique, const unsigned char* pUMods)
{
    MONSTERUNIQUE_CopyUMods(pUnit, pUMods);
    MONSTERUNIQUE_SetTypeFlag(pUnit, 0x800);

    sub_00000001403D7330(pUnit);
    MONSTERUNIQUE_SetBossHcIdx(pUnit, nBossHcIdx);
    sub_00000001403D7400(pUnit);

    if (nTypeFlags & 0x10)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 0x10);
    }
    if (nTypeFlags & 8)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 8);
    }
    if (nTypeFlags & 4)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 4);
    }
    if (nTypeFlags & 2)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 2);
        MONSTERUNIQUE_SetUniqueNo(pUnit, nUnique);
    }
    if (nTypeFlags & 0x200)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 0x200);
        sub_00000001403DDDD0(pUnit, 1);
    }
    if (nTypeFlags & 0x400)
    {
        MONSTERUNIQUE_SetTypeFlag(pUnit, 0x400);
        sub_00000001403DDD40(pUnit, 1);
    }
    return pUnit;
}
