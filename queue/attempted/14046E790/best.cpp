// 0x000000014046E790  ranks a unit: 5 for a player, 4 for a monster whose class record carries either boss flag,
// then 3, 2 and 1 for a monster whose type flags mark it super unique, unique or champion; otherwise 0.

struct MonsterData_14046E790
{
    unsigned char reserved[0x1A];
    unsigned char nTypeFlags;           // 0x1A
};

struct Unit_14046E790
{
    int type;                           // 0x00
    int classId;                        // 0x04
    unsigned char reserved08[0x08];
    MonsterData_14046E790* volatile pMonsterData;    // 0x10
    unsigned char reserved18[0x1A5];
    unsigned char tableIndex;           // 0x1BD
};

struct Record_1400670E0
{
    unsigned char reserved[0x3C];
    unsigned char flags;                // 0x3C
};

Record_1400670E0* sub_00000001400670E0(unsigned char, int); // 0x00000001400670E0

static inline bool IsPlayer_14046E790(const Unit_14046E790* pUnit)
{
    return pUnit && pUnit->type == 0;
}

static inline bool HasRecordFlag_14046E790(const Unit_14046E790* pUnit, unsigned char nFlag)
{
    if (!pUnit || pUnit->type != 1)
        return false;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->tableIndex, pUnit->classId);
    return pRecord && (pRecord->flags & nFlag);
}

static inline bool HasTypeFlag_14046E790(const Unit_14046E790* pUnit, unsigned char nFlag)
{
    return pUnit && pUnit->type == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & nFlag);
}

// 0x000000014046E790
int sub_000000014046E790(const Unit_14046E790* pUnit)
{
    if (IsPlayer_14046E790(pUnit))
        return 5;
    if (HasRecordFlag_14046E790(pUnit, 0x40) || HasRecordFlag_14046E790(pUnit, 0x80))
        return 4;
    if (HasTypeFlag_14046E790(pUnit, 2))
        return 3;
    if (HasTypeFlag_14046E790(pUnit, 8))
        return 2;
    if (HasTypeFlag_14046E790(pUnit, 4))
        return 1;
    return 0;
}
