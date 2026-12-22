typedef unsigned char uint8_t;

struct Record_1400F94C0;
struct StatList;
struct StatRecord;
struct Unit;

struct MonsterData_1402571B0
{
    char unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x004];
    MonsterData_1402571B0* pMonsterData;    // 0x010
    char unk0x018[0x88 - 0x018];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x090];
    uint8_t tableIndex;                     // 0x1BD
};

Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pOwner, int nKey, StatRecord* pInfo);   // 0x0000000140250F10
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

enum
{
    STAT_ARMORCLASS = 31,
    STAT_DAMAGERESIST = 36,
    STAT_MAGICRESIST = 37,
    STAT_FIRERESIST = 39,
    STAT_LIGHTRESIST = 41,
    STAT_COLDRESIST = 43,
    STAT_POISONRESIST = 45,
};

__forceinline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, (StatRecord*)pRecord);
}

__forceinline void SetStat(D2UnitStrc* pUnit, int nStat, int nValue)
{
    sub_0000000140254410((Unit*)pUnit, nStat, nValue, 0);
}

// Raises a monster's resistances (or doubles its defense) by kind; a monster that already has two resistances at
// 100 or more gets nothing, and the raises stop once a second one gets there. Unique and champion monsters are left
// alone.
// 0x00000001402571B0
void sub_00000001402571B0(D2UnitStrc* pUnit, uint8_t nKind)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    if (pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & 0x410))
        return;
    if (nKind == 0x1C)
        SetStat(pUnit, STAT_ARMORCLASS, 2 * GetStat(pUnit, STAT_ARMORCLASS));
    const int nFire = GetStat(pUnit, STAT_FIRERESIST);
    const int nLight = GetStat(pUnit, STAT_LIGHTRESIST);
    const int nCold = GetStat(pUnit, STAT_COLDRESIST);
    const int nPoison = GetStat(pUnit, STAT_POISONRESIST);
    const int nDamage = GetStat(pUnit, STAT_DAMAGERESIST);
    const int nMagic = GetStat(pUnit, STAT_MAGICRESIST);
    unsigned int nImmune = 0;
    if (nFire >= 100)
        ++nImmune;
    if (nLight >= 100)
        ++nImmune;
    if (nCold >= 100)
        ++nImmune;
    if (nPoison >= 100)
        ++nImmune;
    if (nDamage >= 100)
        ++nImmune;
    if (nMagic >= 100)
        ++nImmune;
    if (nImmune >= 2)
        return;
    if (nKind == 8)
    {
        if (nCold < 100)
        {
            SetStat(pUnit, STAT_COLDRESIST, nCold + 40);
            if (nCold + 40 >= 100 && ++nImmune >= 2)
                return;
        }
        if (nFire < 100)
        {
            SetStat(pUnit, STAT_FIRERESIST, nFire + 40);
            if (nFire + 40 >= 100 && ++nImmune >= 2)
                return;
        }
        if (nLight < 100)
            SetStat(pUnit, STAT_LIGHTRESIST, nLight + 40);
    }
    else if (nKind == 9)
        SetStat(pUnit, STAT_FIRERESIST, nFire + 75);
    else if (nKind == 0x12)
        SetStat(pUnit, STAT_COLDRESIST, nCold + 75);
    else if (nKind == 0x11)
        SetStat(pUnit, STAT_LIGHTRESIST, nLight + 75);
    else if (nKind == 0x17)
        SetStat(pUnit, STAT_POISONRESIST, nPoison + 75);
    else if (nKind == 0x19)
        SetStat(pUnit, STAT_MAGICRESIST, nMagic + 20);
    else if (nKind == 0x1B)
    {
        if (nCold < 75)
        {
            SetStat(pUnit, STAT_COLDRESIST, nCold + 20);
            if (nCold + 20 >= 100 && ++nImmune >= 2)
                return;
        }
        if (nFire < 75)
        {
            SetStat(pUnit, STAT_FIRERESIST, nFire + 20);
            if (nFire + 20 >= 100 && ++nImmune >= 2)
                return;
        }
        if (nLight < 75)
            SetStat(pUnit, STAT_LIGHTRESIST, nLight + 20);
    }
    else if (nKind == 0x1C)
        SetStat(pUnit, STAT_DAMAGERESIST, nDamage + 50);
}
