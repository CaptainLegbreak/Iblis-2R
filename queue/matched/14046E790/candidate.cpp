// Ranks a unit for the target list: 5 for a player, 4 for a boss or a prime evil, 3 to 1 for the monster's own
// ranks, and 0 for everything else.

struct MonsterData_14046E790
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
};

struct Unit_14046E790
{
    int nType;                              // 0x00: 0 = player, 1 = monster
    int nClassId;                           // 0x04
    char _unk0x08[0x8];
    MonsterData_14046E790* pMonsterData;    // 0x10
    char _unk0x18[0x1A5];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400670E0
{
    char _unk0x00[0x3C];
    unsigned char nClassFlags[8];           // 0x3C
};

Record_1400670E0* sub_00000001400670E0(unsigned char nDataSet, int nClassId);   // 0x00000001400670E0

inline int UnitGetType(const Unit_14046E790* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nType;
}

inline int UnitGetClass(const Unit_14046E790* pUnit)
{
    return pUnit ? pUnit->nClassId : -1;
}

inline unsigned char UnitGetDataSet(const Unit_14046E790* pUnit)
{
    return pUnit ? pUnit->nDataSet : 0;
}

inline MonsterData_14046E790* UnitGetMonsterData(const Unit_14046E790* pUnit)
{
    if (!pUnit || UnitGetType(pUnit) != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline int IsBoss(const Unit_14046E790* pUnit)
{
    if (!pUnit || UnitGetType(pUnit) != 1)
        return 0;
    const Record_1400670E0* pRecord = sub_00000001400670E0(UnitGetDataSet(pUnit), UnitGetClass(pUnit));
    if (!pRecord)
        return 0;
    return pRecord->nClassFlags[0] & (1 << 6);
}

inline int ClassHasFlag(unsigned char nDataSet, int nClassId, int nFlag)
{
    const Record_1400670E0* pRecord = sub_00000001400670E0(nDataSet, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nClassFlags[nFlag >> 3] & (1 << (nFlag & 7));
}

inline int IsPrimeEvil(const Unit_14046E790* pUnit)
{
    if (UnitGetType(pUnit) != 1)
        return 0;
    return ClassHasFlag(UnitGetDataSet(pUnit), UnitGetClass(pUnit), 7);
}

inline bool MonsterTestFlag(const Unit_14046E790* pUnit, unsigned short nFlag)
{
    const MonsterData_14046E790* pData = UnitGetMonsterData(pUnit);
    if (!pData)
        return false;
    if (pData->nTypeFlags & nFlag)
        return true;
    return false;
}

// 0x000000014046E790
int sub_000000014046E790(const Unit_14046E790* pUnit)
{
    if (!UnitGetType(pUnit))
        return 5;
    if (IsBoss(pUnit) || IsPrimeEvil(pUnit))
        return 4;
    if (MonsterTestFlag(pUnit, 2))
        return 3;
    if (MonsterTestFlag(pUnit, 8))
        return 2;
    if (MonsterTestFlag(pUnit, 4))
        return 1;
    return 0;
}
