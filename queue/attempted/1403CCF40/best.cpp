// Iblis-Codex: ITEMS_RollSetItemRecord (Source/D2Game/ITEMS/ItemsMagic.cpp).
#include "D2Assert.h"
#include <stdint.h>

struct D2UnitStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct ItemData
{
    int nQuality;                           // 0x00
    D2SeedStrc tSeed;                       // 0x04
    char aPad0C[0xC];
    unsigned int flags;                     // 0x18
    char aPad1C[0x1C];
    int nItemLevel;                         // 0x38
};
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    char aPad008[8];
    ItemData* pItemData;                    // 0x010
};
struct Record_14025BCE0
{
    char aPad00[0x80];
    unsigned int nValueA;                   // 0x80
};
#pragma pack(push, 1)
struct D2SetItemsTxt
{
    char aPad00[0x22];
    unsigned short wVersion;                // 0x22
    char aPad24[4];
    unsigned int dwItemCode;                // 0x28
    unsigned char nFlags;                   // 0x2C
    char aPad2D[3];
    short nSetId;                           // 0x30
    char aPad32[2];
    short wLvl;                             // 0x34
    char aPad36[2];
    int nRarity;                            // 0x38
    char aPad3C[0x4E];
    short nFirstLadderSeason;               // 0x8A
    short nLastLadderSeason;                // 0x8C
    char aPad8E[2];
    unsigned int dwSpawnCalc;               // 0x90
    char aPad94[0x138];
};
#pragma pack(pop)
struct D2DataTablesStrc
{
    char aPad0000[0x13C8];
    D2SetItemsTxt* pSetItemsTxt;            // 0x13C8
    unsigned long long nSetItemsTxtRecordCount;   // 0x13D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnk8;                            // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2GameStrc
{
    char aPad000[0x101];
    unsigned char nGameType;                // 0x101
    char aPad102[4];
    unsigned char nVersion;                 // 0x106
    char aPad107;
    int nLadderSeason;                      // 0x108
};
struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char aPad08[0x48];
    int nItemIndex;                         // 0x50
    char aPad54[0x6C];
    unsigned char dwFlags2;                 // 0xC0
};
struct RarityData
{
    int nIndex;                             // 0x00
    int nRarity;                            // 0x04
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
int sub_00000001402C22A0(unsigned char version, D2UnitStrc* pUnit, unsigned int calc);   // 0x00000001402C22A0
void sub_0000000140273BC0(Unit* item, int fileIndex);   // 0x0000000140273BC0
void sub_00000001402D0040(int nType, D2UnitStrc* pUnit, Unit* pItem, void* pProperty, int nUnused);   // 0x00000001402D0040

__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline ItemData* ITEMS_GetItemData(Unit* pItem)
{
    return pItem && pItem->type == 4 ? pItem->pItemData : nullptr;
}
__forceinline int ITEMS_GetItemLevel(Unit* pItem)
{
    ItemData* const pData = ITEMS_GetItemData(pItem);
    if (!pData)
        return 1;
    if (pData->nItemLevel < 1)
    {
        pData->nItemLevel = 1;
        return 1;
    }
    return pData->nItemLevel;
}
__forceinline D2SeedStrc* ITEMS_GetItemSeed(Unit* pItem)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return &pItem->pItemData->tSeed;
    return nullptr;
}
__forceinline void ITEMS_ClearItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        pItem->pItemData->flags &= ~dwFlag;
}
__forceinline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nNext);
    pSeed->nHighSeed = static_cast<unsigned int>(nNext >> 32);
    return nNext;
}
__forceinline unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % nMax;
    return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
}
// Whether a record's ladder seasons let it drop in this game.
__forceinline bool ITEMS_CheckLadder(D2GameStrc* pGame, const D2SetItemsTxt* pRecord)
{
    if (pGame->nGameType)
        return true;
    if (!pRecord->nFirstLadderSeason || pRecord->nLastLadderSeason < 0)
        return true;
    if (!pGame->nLadderSeason)
        return false;
    return pRecord->nFirstLadderSeason <= 0;
}

// Picks a set item for an item being dropped, by rarity, and gives it that item's properties.
// 0x00000001403CCF40
int sub_00000001403CCF40(D2GameStrc* pGame, Unit* pItem, D2ItemDropStrc* pItemDrop)
{
    int nLegibleSets = 0;
    int nAccumulatedRarity = 0;
    Record_14025BCE0* const pItemRecord = sub_000000014025BCE0(pGame->nVersion, pItem ? pItem->classId : -1);
    if (!pItemRecord)
        return 0;
    const unsigned short nItemFormat = sub_0000000140275C80(pItem);
    const unsigned int dwCode = pItemRecord->nValueA;
    const int nItemLevel = ITEMS_GetItemLevel(pItem);

    RarityData aRarity[256];
    D2DataTablesStrc* const pTables = GetDataTables(pGame->nVersion);
    D2SetItemsTxt* pRecord = pTables->pSetItemsTxt;
    int nFileIndex = -1;
    for (unsigned long long i = 0; i < pTables->nSetItemsTxtRecordCount; ++i, ++pRecord)
    {
        if (dwCode != pRecord->dwItemCode)
            continue;
        if (pRecord->wVersion >= 100 && nItemFormat < 100)
            continue;
        if (pRecord->nFlags & 4)
            continue;
        if (!ITEMS_CheckLadder(pGame, pRecord))
            continue;
        if (pRecord->wLvl > nItemLevel)
            continue;
        if (pRecord->nSetId == 29 && !(pItemDrop->dwFlags2 & 1))
            continue;
        if (pItemDrop->nItemIndex && static_cast<unsigned int>(pItemDrop->nItemIndex - 1) == i)
        {
            nFileIndex = static_cast<int>(i);
            break;
        }
        if (!(pRecord->nFlags & 1))
            continue;
        if (pRecord->dwSpawnCalc != -1 && !sub_00000001402C22A0(pGame->nVersion, pItemDrop->pUnit, pRecord->dwSpawnCalc))
            continue;
        const int nRarity = pRecord->nRarity ? pRecord->nRarity : 1;
        aRarity[nLegibleSets].nIndex = static_cast<int>(i);
        aRarity[nLegibleSets].nRarity = nRarity;
        ++nLegibleSets;
        nAccumulatedRarity += nRarity;
    }

    if (nFileIndex < 0)
    {
        if (!nAccumulatedRarity)
            return 0;
        int nChance = ITEMS_RollLimitedRandomNumber(ITEMS_GetItemSeed(pItem), nAccumulatedRarity);
        int nCounter = 0;
        for (; nCounter < nLegibleSets; ++nCounter)
        {
            if (nChance < aRarity[nCounter].nRarity)
                break;
            nChance -= aRarity[nCounter].nRarity;
        }
        if (nCounter >= nLegibleSets)
            return 0;
        nFileIndex = aRarity[nCounter].nIndex;
    }
    sub_0000000140273BC0(pItem, nFileIndex);
    ITEMS_ClearItemFlag(pItem, 0x10);
    sub_00000001402D0040(4, nullptr, pItem, nullptr, 0);
    return 1;
}
