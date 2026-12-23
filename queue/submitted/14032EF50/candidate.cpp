// Rolls the quality a dropped item gets, from the item's ratios, its level and the player's magic find.
#include "D2Assert.h"

struct Record_14025BCE0
{
    char unk000[0x10D];
    unsigned char nLevel;                   // 0x10D
    char unk10E[0x20];
    short wType;                            // 0x12E
    char unk130[9];
    unsigned char nUnique;                  // 0x139
    unsigned char nFlag13A;                   // 0x13A
};
struct Record_14026DAD0
{
    char unk00[0x14];
    unsigned char nMagic;                   // 0x14
    unsigned char nRare;                    // 0x15
    unsigned char nNormal;                  // 0x16
};
struct Entry_140261E60
{
    int dwUnique;                           // 0x00
    int dwUniqueDivisor;                    // 0x04
    int dwUniqueMin;                        // 0x08
    int dwRare;                             // 0x0C
    int dwRareDivisor;                      // 0x10
    int dwRareMin;                          // 0x14
    int dwSet;                              // 0x18
    int dwSetDivisor;                       // 0x1C
    int dwSetMin;                           // 0x20
    int dwMagic;                            // 0x24
    int dwMagicDivisor;                     // 0x28
    int dwMagicMin;                         // 0x2C
    int dwHiQuality;                        // 0x30
    int dwHiQualityDivisor;                 // 0x34
    int dwNormal;                           // 0x38
    int dwNormalDivisor;                    // 0x3C
};
struct D2QualityModsStrc
{
    unsigned short wMagic;                  // 0x00
    unsigned short wRare;                   // 0x02
    unsigned short wSet;                    // 0x04
    unsigned short wUnique;                 // 0x06
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2AiControlStrc
{
    char unk00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char unk00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk08[8];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk18[0x10];
    D2SeedStrc pSeed;                       // 0x28
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Record_14026DAD0* sub_000000014026DAD0(unsigned char nVersion, int nId);   // 0x000000014026DAD0
// The third argument is never read, so the link dropped it, and what the original passed isn't known (Iblis-Codex: the
// game's difficulty); the nullptr stands for it.
Entry_140261E60* sub_0000000140261E60(unsigned char nVersion, unsigned int nItemId, void* pUnused, unsigned short nItemFormat);   // 0x0000000140261E60
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254600
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0

inline int Max(const int& a, const int& b)
{
    return a > b ? a : b;
}
inline int ITEMS_GetItemTypeFromItemId(unsigned char nVersion, unsigned int nItemId)
{
    Record_14025BCE0* pItemsTxtRecord = sub_000000014025BCE0(nVersion, nItemId);
    if (!pItemsTxtRecord)
        return -1;
    return pItemsTxtRecord->wType;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl && pAiControl->pGame)
            return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}
inline int ITEMS_GetMagicFindBonus(D2UnitStrc* pPlayer)
{
    if (!pPlayer)
        return 0;
    switch (pPlayer->dwUnitType)
    {
    case 0:
    case 1:
    {
        int nMagicBonus = STATLIST_UnitGetItemStatOrSkillStatValue(pPlayer, 80, 0);
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pPlayer);
        if (pOwner)
            nMagicBonus += STATLIST_UnitGetItemStatOrSkillStatValue(pOwner, 80, 0);
        return nMagicBonus;
    }
    }
    return 0;
}
__forceinline int ITEMS_GetDiminishedMagicFind(int nMagicFind, int nFactor, int nFactor2)
{
    if (nMagicFind <= 110)
        return nMagicFind;
    nMagicFind -= 100;
    nFactor2 *= nMagicFind;
    nMagicFind += nFactor;
    return nFactor2 / nMagicFind + 100;
}
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ULL * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const int nCount = nMax;
    if (nCount & (nCount - 1))
        return SEED_RollRandomNumber(pSeed) % nCount;
    return SEED_RollRandomNumber(pSeed) & (nCount - 1);
}
__forceinline unsigned int ITEMS_RollLimitedRandomNumber(D2UnitStrc* pItem, int nMax)
{
    D2_ASSERT(pItem);
    return SEED_RollLimitedRandomNumber(&pItem->pSeed, nMax);
}

// 0x000000014032EF50
int ITEMS_RollDropQuality(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pPlayer, int nItemLevel, int nItemId, D2QualityModsStrc* pMods)
{
    int bMagicFind = 0;
    int nChance;

    Record_14025BCE0* pItemsTxtRecord = sub_000000014025BCE0(pGame->nItemsTxtVersion, nItemId);
    if (!pItemsTxtRecord)
        return 0;

    Record_14026DAD0* pItemTypesTxtRecord = sub_000000014026DAD0(pGame->nItemsTxtVersion, ITEMS_GetItemTypeFromItemId(pGame->nItemsTxtVersion, nItemId));
    if (!pItemTypesTxtRecord)
        return 0;

    if (pItemTypesTxtRecord->nNormal)
        return 2;
    if (pItemsTxtRecord->nUnique)
        return 7;
    if (pItemTypesTxtRecord->nMagic && pItemsTxtRecord->nFlag13A)
        return 7;

    Entry_140261E60* pItemRatioTxtRecord = sub_0000000140261E60(pGame->nItemsTxtVersion, nItemId, nullptr, 100);
    D2_ASSERT(pItemRatioTxtRecord);

    const int nLevel = nItemLevel - pItemsTxtRecord->nLevel;
    int nMagicFind = ITEMS_GetMagicFindBonus(pPlayer);
    if (nMagicFind)
    {
        if (nMagicFind <= -100)
            goto Superior;
        bMagicFind = 1;
    }
    nMagicFind += 100;

    nChance = (pItemRatioTxtRecord->dwUnique - nLevel / pItemRatioTxtRecord->dwUniqueDivisor) * 128;
    if (bMagicFind)
    {
        const int nDiminished = ITEMS_GetDiminishedMagicFind(nMagicFind, 250, 250);
        if (nDiminished)
            nChance = nChance * 100 / nDiminished;
    }
    nChance = Max(nChance, pItemRatioTxtRecord->dwUniqueMin);
    nChance -= nChance * pMods->wUnique / 1024;
    if (nChance <= 0)
        return 7;
    if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
        return 7;

    nChance = (pItemRatioTxtRecord->dwSet - nLevel / pItemRatioTxtRecord->dwSetDivisor) * 128;
    if (bMagicFind)
    {
        const int nDiminished = ITEMS_GetDiminishedMagicFind(nMagicFind, 500, 500);
        if (nDiminished)
            nChance = nChance * 100 / nDiminished;
    }
    nChance = Max(nChance, pItemRatioTxtRecord->dwSetMin);
    nChance -= nChance * pMods->wSet / 1024;
    if (nChance <= 0)
        return 5;
    if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
        return 5;

    if (pItemTypesTxtRecord->nRare)
    {
        nChance = (pItemRatioTxtRecord->dwRare - nLevel / pItemRatioTxtRecord->dwRareDivisor) * 128;
        if (bMagicFind)
        {
            const int nDiminished = ITEMS_GetDiminishedMagicFind(nMagicFind, 600, 600);
            if (nDiminished)
                nChance = nChance * 100 / nDiminished;
        }
        nChance = Max(nChance, pItemRatioTxtRecord->dwRareMin);
        nChance -= nChance * pMods->wRare / 1024;
        if (nChance <= 0)
            return 6;
        if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
            return 6;
    }

    if (pItemTypesTxtRecord->nMagic)
        return 4;

    nChance = (pItemRatioTxtRecord->dwMagic - nLevel / pItemRatioTxtRecord->dwMagicDivisor) * 128;
    if (bMagicFind)
        nChance = nChance * 100 / nMagicFind;
    nChance = Max(nChance, pItemRatioTxtRecord->dwMagicMin);
    nChance -= nChance * pMods->wMagic / 1024;
    if (nChance <= 0)
        return 4;
    if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
        return 4;

Superior:
    nChance = (pItemRatioTxtRecord->dwHiQuality - nLevel / pItemRatioTxtRecord->dwHiQualityDivisor) * 128;
    if (nChance <= 0)
        return 3;
    if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
        return 3;

    nChance = (pItemRatioTxtRecord->dwNormal - nLevel / pItemRatioTxtRecord->dwNormalDivisor) * 128;
    if (nChance <= 0)
        return 2;
    if (ITEMS_RollLimitedRandomNumber(pItem, nChance) < 128)
        return 2;
    return 1;
}
