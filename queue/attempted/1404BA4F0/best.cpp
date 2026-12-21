// 0x00000001404BA4F0  ranks a unit: 5 for a player, 4 for a monster whose class record carries either boss flag,
// then 3, 2 and 1 for a monster whose type flags mark it super unique, unique or champion; otherwise 0.

struct MonsterData_1404BA4F0
{
    unsigned char reserved[0x1A];
    unsigned char nTypeFlags;           // 0x1A
};

struct Unit_1404BA4F0
{
    int type;                           // 0x00
    int classId;                        // 0x04
    unsigned char reserved08[0x08];
    MonsterData_1404BA4F0* volatile pMonsterData;    // 0x10
    unsigned char reserved18[0x1A5];
    unsigned char tableIndex;           // 0x1BD
};

struct Record_14006CAE0
{
    unsigned char reserved[0x3C];
    unsigned char flags;                // 0x3C
};

Record_14006CAE0* sub_000000014006CAE0(unsigned char, int); // 0x000000014006CAE0

static inline bool IsPlayer_1404BA4F0(const Unit_1404BA4F0* pUnit)
{
    return pUnit && pUnit->type == 0;
}

static inline bool HasRecordFlag_1404BA4F0(const Unit_1404BA4F0* pUnit, unsigned char nFlag)
{
    if (!pUnit || pUnit->type != 1)
        return false;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->classId);
    return pRecord && (pRecord->flags & nFlag);
}

static inline bool HasTypeFlag_1404BA4F0(const Unit_1404BA4F0* pUnit, unsigned char nFlag)
{
    return pUnit && pUnit->type == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & nFlag);
}

// 0x00000001404BA4F0
int sub_00000001404BA4F0(const Unit_1404BA4F0* pUnit)
{
    if (IsPlayer_1404BA4F0(pUnit))
        return 5;
    if (HasRecordFlag_1404BA4F0(pUnit, 0x40) || HasRecordFlag_1404BA4F0(pUnit, 0x80))
        return 4;
    if (HasTypeFlag_1404BA4F0(pUnit, 2))
        return 3;
    if (HasTypeFlag_1404BA4F0(pUnit, 8))
        return 2;
    if (HasTypeFlag_1404BA4F0(pUnit, 4))
        return 1;
    return 0;
}
