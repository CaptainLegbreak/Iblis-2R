#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc;
struct StatList;
struct StatRecord;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x58];
    StatList* pStatListEx;                  // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_140214DE0
{
    char unk0x000[0x142];
    unsigned char nThrowable;               // 0x142
};

int IsA(void* pItem, int nType);   // 0x000000014022CD00
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_0000000140363F40(void* pContext, void* pObject, bool bMatched);   // 0x0000000140363F40
int sub_000000014022BB30(D2UnitStrc* pItem);   // 0x000000014022BB30
void sub_000000014020E5D0(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void sub_00000001403122E0(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
void sub_00000001402D45A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D45A0

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->pStatListEx;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, nStat << 16 | nLayer, pRecord);
}

inline bool ITEMS_CheckIfThrowable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return false;
    Record_140214DE0* pItemsTxt = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nThrowable != 0;
}

inline void ITEMS_SetDurability(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nDurability)
{
    if (pUnit->dwUnitType == 0)
    {
        D2ClientStrc* pClient = pUnit->pPlayerData->pClient;
        sub_000000014020E5D0(pItem, 72, nDurability, 0);
        if (pClient)
            sub_00000001403122E0(pClient, pItem, 0, 72, nDurability, 0);   // the third one is not read; the original does not show what it was
    }
    else
    {
        sub_000000014020E5D0(pItem, 72, nDurability, 0);
    }
}

// Wears a weapon by a chance: a throwing one loses one of its stack, any other nLoss of its durability, and breaks at 0.
// 0x000000014041FE20
void sub_000000014041FE20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nChance, int nLoss)
{
    if (!IsA(pItem, 45))
        return;
    if (ITEMS_CheckIfThrowable(pItem))
    {
        if (STATLIST_UnitGetStatValue(pItem, 70, 0) > 0)
        {
            const int nRoll = SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
            if (nRoll < nChance)
                sub_0000000140363F40(pGame, pUnit, false);
        }
    }
    else if (sub_000000014022BB30(pItem))
    {
        const int nRoll = SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
        if (nRoll < nChance)
        {
            int nDurability = STATLIST_UnitGetStatValue(pItem, 72, 0) - nLoss;
            if (nDurability < 0)
                nDurability = 0;
            if (nDurability)
                ITEMS_SetDurability(pUnit, pItem, nDurability);
            else
                sub_00000001402D45A0(pGame, pUnit, pItem);
        }
    }
}
