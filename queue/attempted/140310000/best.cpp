// Iblis-Codex PLAYER_DropGold (1.14d 0x00535510, Source/D2Game/PLAYER/Player.cpp), made x64.
#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    StatList* stats;                        // 0x88
    char p90[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x0000000140281150
int sub_0000000140283BB0(D2UnitStrc* pUnit);   // 0x0000000140283BB0
void sub_000000014032E0A0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue, D2UnitStrc** ppGoldPiles, int* pCount);   // 0x000000014032E0A0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260

// SUnit.cpp, inlined by LTCG
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

// Statlist.cpp, inlined by LTCG
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// inlined by LTCG
inline void D2GAME_SetStatOrResetGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (nValue < 0 || pUnit->dwUnitType == 0 && nValue > sub_0000000140283BB0(pUnit))
        nValue = 0;
    STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
}

// 0x0000000140310000
int PLAYER_DropGold(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnitGUID, int nValue)
{
    D2_ASSERT(pGame);

    if (SUNIT_GetServerUnit(pGame, 0, nUnitGUID) != pUnit)
        return 0;

    if (nValue < 0)
        return 0;

    if (nValue > STATLIST_UnitGetStatValue(pUnit, 14, 0))
        return 0;

    if (nValue > sub_0000000140283BB0(pUnit))
        return 0;

    if (nValue)
    {
        D2_ASSERT(pUnit);

        unsigned int nGoldValue = nValue;
        if (nGoldValue > 2000000000)
            nGoldValue = 2000000000;

        D2UnitStrc* pGoldPiles[0x20];
        int nCount = 0;
        sub_000000014032E0A0(pGame, pUnit, nGoldValue, pGoldPiles, &nCount);
        for (int i = 0; i < nCount; ++i)
        {
            D2UnitStrc* pItem = pGoldPiles[i];
            if (pUnit->dwUnitType == 0)
                sub_0000000140281150(pItem, pUnit);

            const int nUnitGold = STATLIST_UnitGetStatValue(pUnit, 14, 0);
            D2GAME_SetStatOrResetGold(pUnit, 14, nUnitGold - STATLIST_UnitGetStatValue(pItem, 14, 0));
        }
    }

    return 1;
}
