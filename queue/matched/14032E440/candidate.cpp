struct D2GameStrc;
struct StatRecord;

struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x88 - 0x04];
    StatList* stats;                  // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

int sub_0000000140283BB0(D2UnitStrc* unit);   // 0x0000000140283BB0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_000000014032E0A0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue, char* szBuffer, void* pResult);   // 0x000000014032E0A0
int sub_0000000140254590(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x0000000140254590
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0
void sub_0000000140254410(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStat << 16, pRecord);
}

struct DropResult_14032E0A0
{
    long long n00;
    long long n08;
};

inline void ITEMS_DropGoldPile(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue)
{
    char aBuffer[256];
    DropResult_14032E0A0 tResult;
    sub_000000014032E0A0(pGame, pUnit, nValue, aBuffer, &tResult);
}

inline void PLRTRADE_AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nSum = sub_0000000140254590(pUnit, nStat, 0) + nValue;
    if (nSum < 0 || (pUnit->dwUnitType == 0 && nSum > sub_0000000140283BB0(pUnit)))
        sub_0000000140254410(pUnit, nStat, 0, 0);
    else
        sub_00000001402544F0(pUnit, nStat, nValue);
}

// ITEMS_HandleGoldTransaction (Iblis-Codex): gives a unit gold up to what it can carry and drops the rest.
// 0x000000014032E440
void sub_000000014032E440(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue)
{
    const unsigned int nGoldLimit = sub_0000000140283BB0(pUnit);
    const unsigned int nGold = STATLIST_GetBaseStat(pUnit, 14);
    if (nGold == nGoldLimit)
    {
        ITEMS_DropGoldPile(pGame, pUnit, nValue);
    }
    else if (nGold + nValue > nGoldLimit)
    {
        PLRTRADE_AddGold(pUnit, 14, nGoldLimit - nGold);
        ITEMS_DropGoldPile(pGame, pUnit, nValue + nGold - nGoldLimit);
    }
    else
    {
        PLRTRADE_AddGold(pUnit, 14, nValue);
    }
}
