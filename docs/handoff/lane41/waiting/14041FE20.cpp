#include "D2Assert.h"

struct D2StatListStrc;
struct D2GameStrc;
struct D2ClientStrc;
struct StatRecord_1400DD5D0;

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
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_140214DE0
{
    char _unk0x00[0x142];
    unsigned char nQuest;               // 0x142
};

int ITEMSIsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nItemId);   // 0x0000000140214DE0
int sub_000000014022BB30(D2UnitStrc* pItem);   // 0x000000014022BB30
void SKILLS_ConsumeWeaponOrAmmoQuantity(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bMatched);   // 0x0000000140363F40
// iblis: differs the same object, seen through the types this unit names
StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object, seen through the types this unit names
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void D2GAME_PACKETS_SendPacket0x3E(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
// iblis: differs the same objects under the types this unit uses
void ITEMMODE_BreakItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D45A0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nDataSet, pItem->dwClassId);
        D2_ASSERT(pItemsTxtRecord);
        return pItemsTxtRecord->nQuest;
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
// 0x000000014041FE20
void SKILLS_DamageImpaleWeapon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nChance, int nAmount)
{
    if (!ITEMSIsA(pItem, 0x2D))
    {
        return;
    }

    if (ITEMS_CheckIfStackable(pItem))
    {
        if (STATLIST_UnitGetStatValue(pItem, 70, 0) > 0 && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
        {
            SKILLS_ConsumeWeaponOrAmmoQuantity(pGame, pUnit, false);
        }
    }
    else if (sub_000000014022BB30(pItem) && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
    {
        int nNewDurability = STATLIST_UnitGetStatValue(pItem, 72, 0) - nAmount;
        if (nNewDurability < 0)
        {
            nNewDurability = 0;
        }

        if (nNewDurability)
        {
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
            STATLIST_SetUnitStat(pItem, 72, nNewDurability, 0);
            if (pClient != nullptr)
            {
                D2GAME_PACKETS_SendPacket0x3E(pClient, pItem, 0, 72, nNewDurability, 0);
            }
        }
        else
        {
            ITEMMODE_BreakItem(pGame, pUnit, pItem);
        }
    }
}
