#include "D2Assert.h"

struct D2StatListStrc;
struct D2GameStrc;
struct D2ClientStrc;
struct StatRecord_1400F94C0;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x28
    char _unk0x30[0x88 - 0x30];
    D2StatListStrc* pStatListEx;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2ItemsTxt
{
    char _unk0x00[0x142];
    unsigned char nStackable;               // 0x142
};

int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
D2ItemsTxt* sub_000000014025BCE0(unsigned char nVersion, int nItemId);   // 0x000000014025BCE0
int sub_0000000140272840(D2UnitStrc* pItem);   // 0x0000000140272840
void sub_00000001403AFC50(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bMatched);   // 0x00000001403AFC50
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
void sub_0000000140254410(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void sub_000000014031E090(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x000000014031E090

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->pStatListEx;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemsTxt* pItemsTxtRecord = sub_000000014025BCE0(pItem->nDataSet, pItem->dwClassId);
        D2_ASSERT(pItemsTxtRecord);
        return pItemsTxtRecord->nStackable;
    }

    return 0;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = static_cast<unsigned long long>(pSeed->nHighSeed) + static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }

    return pPlayer->pPlayerData->pClient;
}

// Wears the weapon an impaling attack used: a stack loses one, another weapon some durability, and breaks when none is left.
// After Iblis-Codex's SKILLS_DamageImpaleWeapon.
// 0x000000014046B580
void SKILLS_DamageImpaleWeapon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nChance, int nAmount)
{
    if (!IsA(pItem, 0x2D))
    {
        return;
    }

    if (ITEMS_CheckIfStackable(pItem))
    {
        if (STATLIST_UnitGetStatValue(pItem, 70, 0) > 0 && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
        {
            sub_00000001403AFC50(pGame, pUnit, false);
        }
    }
    else if (sub_0000000140272840(pItem) && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
    {
        int nNewDurability = STATLIST_UnitGetStatValue(pItem, 72, 0) - nAmount;
        if (nNewDurability < 0)
        {
            nNewDurability = 0;
        }

        if (nNewDurability)
        {
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
            sub_0000000140254410(pItem, 72, nNewDurability, 0);
            if (pClient != nullptr)
            {
                sub_000000014035D530(pClient, pItem, 0, 72, nNewDurability, 0);
            }
        }
        else
        {
            sub_000000014031E090(pGame, pUnit, pItem);
        }
    }
}
