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

int sub_000000014023CC10(D2UnitStrc* unit);   // 0x000000014023CC10
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_00000001402E4E00(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue, char* szBuffer, void* pResult);   // 0x00000001402E4E00
int sub_000000014020E750(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x000000014020E750
void sub_000000014020E6B0(D2UnitStrc* unit, int stat, int amount);   // 0x000000014020E6B0
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, nStat << 16, pRecord);
}

struct DropResult_1402E4E00
{
    long long n00;
    long long n08;
};

inline void ITEMS_DropGoldPile(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue)
{
    char aBuffer[256];
    DropResult_1402E4E00 tResult;
    sub_00000001402E4E00(pGame, pUnit, nValue, aBuffer, &tResult);
}

inline void PLRTRADE_AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nSum = sub_000000014020E750(pUnit, nStat, 0) + nValue;
    if (nSum < 0 || (pUnit->dwUnitType == 0 && nSum > sub_000000014023CC10(pUnit)))
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
    else
        sub_000000014020E6B0(pUnit, nStat, nValue);
}

// ITEMS_HandleGoldTransaction (Iblis-Codex): gives a unit gold up to what it can carry and drops the rest.
// 0x00000001402E51A0
void sub_00000001402E51A0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue)
{
    const unsigned int nGoldLimit = sub_000000014023CC10(pUnit);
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
