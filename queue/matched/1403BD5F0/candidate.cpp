typedef unsigned char uint8_t;

struct Record_1400F94C0;
struct StatList;
struct StatRecord;
struct Unit;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x004];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x090];
    uint8_t tableIndex;                     // 0x1BD
};

Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pOwner, int nKey, StatRecord* pInfo);   // 0x0000000140250F10
int sub_0000000140254590(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254590
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
int sub_0000000140283BB0(Unit* unit);   // 0x0000000140283BB0

enum
{
    STAT_GOLD = 14,
    STAT_GOLDBANK = 15,
};

// The unit's value of a stat through its stat list and the stat's record (0 without either).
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

// Adds to the gold or stashed gold; a result below zero or over the limit (a player's inventory limit, 2,500,000
// in the stash) empties it instead.
__forceinline void AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nNew = sub_0000000140254590((Unit*)pUnit, nStat, 0) + nValue;
    if (nNew < 0)
        sub_0000000140254410((Unit*)pUnit, nStat, 0, 0);
    else if (pUnit->dwUnitType == 0 && nNew > (nStat == STAT_GOLD ? sub_0000000140283BB0((Unit*)pUnit) : 2500000))
        sub_0000000140254410((Unit*)pUnit, nStat, 0, 0);
    else
        sub_00000001402544F0(pUnit, nStat, nValue);
}

// Takes an amount of gold from the unit, from the gold carried first and the rest from the stash. Returns 0, taking
// nothing, when both together hold less.
// 0x00000001403BD5F0
int sub_00000001403BD5F0(void* pGame, D2UnitStrc* pUnit, int nAmount)
{
    const int nGold = GetStat(pUnit, STAT_GOLD);
    const int nBank = GetStat(pUnit, STAT_GOLDBANK);
    if (nBank + nGold < nAmount)
        return 0;
    if (nAmount <= nGold)
    {
        AddGold(pUnit, STAT_GOLD, -nAmount);
    }
    else
    {
        AddGold(pUnit, STAT_GOLD, -nGold);
        AddGold(pUnit, STAT_GOLDBANK, nGold - nAmount);
    }
    return 1;
}
