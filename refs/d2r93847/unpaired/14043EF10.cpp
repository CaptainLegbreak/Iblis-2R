// 0x000000014043EF10  Source/D2Game/Items/Items.cpp
// Adapted from Iblis-Codex D2GAME_InitItemStats (1.14d 0x00557AB0): rolls a new item's base stats (gold amount,
// quiver/stack quantity, block, speed, durability, armor class or weapon damage), its inventory graphic and then
// its quality; a quest item that checks difficulty gets the game's difficulty in a state-0x40 stat list. D2R reads
// the seed and ids through accessors, asserts the stack sizes and the record, and passes the data-table set.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2ItemsTxt
{
    char _unk0x000[0xE0];
    int dwSpeed;                                     // +0xE0
    char _unk0x0E4[0x3C];
    unsigned char nBlock;                            // +0x120
    unsigned char nDurability;                       // +0x121
    char _unk0x122[0x18];
    unsigned char nQuest;                            // +0x13A
    unsigned char nQuestDiffCheck;                   // +0x13B
};

struct D2ItemDropStrc
{
    char _unk0x00[0x18];
    int nItemLvl;                                    // +0x18
    char _unk0x1C[0x48];
    int nQtyOverride;                                // +0x64
};

int ITEMS_GetPrimaryType(D2UnitStrc* pUnit);   // 0x0000000140372C90
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetInventoryGoldLimit(D2UnitStrc* pUnit);   // 0x000000014034B320
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int ITEMS_GetQuiverType(D2UnitStrc* pUnit);   // 0x0000000140371E90
int ITEMS_GetMinStack(D2UnitStrc* pUnit);   // 0x0000000140371AB0
int sub_00000001403719E0(D2UnitStrc* pItem);   // 0x00000001403719E0
void sub_00000001402F7940(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7940
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
void sub_0000000140442900(D2UnitStrc* pItem);   // 0x0000000140442900
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pUnit);   // 0x0000000140374660
int ITEMS_IsMagSetRarUniCrfOrTmp(D2UnitStrc* pItem);   // 0x00000001403741C0
void sub_0000000140442A00(D2UnitStrc* pItem);   // 0x0000000140442A00
int ITEMS_GetSpawnStack(D2UnitStrc* pUnit);   // 0x0000000140372AD0
void ITEMMODS_RollItemRowAndValue(D2UnitStrc* pItem);   // 0x00000001403D3480
unsigned char sub_0000000140372F80(D2UnitStrc* pItem);   // 0x0000000140372F80
void sub_000000014036D9B0(D2UnitStrc* pItem, unsigned char nIndex);   // 0x000000014036D9B0
int sub_0000000140442D60(D2GameStrc* pGame, D2UnitStrc** ppItem, D2ItemDropStrc* pItemDrop);   // 0x0000000140442D60
D2StatListStrc* sub_00000001402F5B80(D2UnitStrc* pUnit, int nState, unsigned int nFlags);   // 0x00000001402F5B80
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static inline unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

static inline void ITEMS_SetGoldStat(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
    {
        return;
    }

    if (nValue < 0)
    {
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
        return;
    }

    if (UNITS_GetUnitType(pUnit) == 0)
    {
        if (nValue > UNITS_GetInventoryGoldLimit(pUnit))
        {
            STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
            return;
        }
    }

    STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
}

static inline void ITEMS_RollVarInvGfx(D2UnitStrc* pItem)
{
    if (sub_0000000140372F80(pItem))
    {
        sub_000000014036D9B0(pItem, ITEMS_RollLimitedRandomNumber(UNITS_GetSeed(pItem), sub_0000000140372F80(pItem)));
    }
}

static inline unsigned int D2_MinU(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

// 0x000000014043EF10
int sub_000000014043EF10(D2GameStrc* pGame, D2UnitStrc** ppItem, D2ItemDropStrc* pItemDrop, int bQuestItem)
{
    if (ITEMS_GetPrimaryType(*ppItem) == 4)
    {
        int nQuantity = 1;
        if (pItemDrop)
        {
            const int nItemLevel = pItemDrop->nItemLvl;
            D2SeedStrc* pSeed = UNITS_GetSeed(*ppItem);
            nQuantity = SEED_RollLimitedRandomNumber(pSeed, 5 * nItemLevel) + nItemLevel;
            if (nQuantity <= 0)
            {
                nQuantity = 1;
            }

            if (pItemDrop->nQtyOverride > 0)
            {
                nQuantity = pItemDrop->nQtyOverride;
            }
        }

        ITEMS_SetGoldStat(*ppItem, 14, nQuantity);
    }
    else if (ITEMS_GetQuiverType(*ppItem))
    {
        const int nMinStack = ITEMS_GetMinStack(*ppItem);
#line 1730 "D2Game\\src\\Items\\Items.cpp"
        D2_ASSERT(nMinStack >= 0);
        const int nMaxStack = sub_00000001403719E0(*ppItem);
#line 1732 "D2Game\\src\\Items\\Items.cpp"
        D2_ASSERT(nMaxStack >= 0);
        int nQuantity = nMinStack + ITEMS_RollLimitedRandomNumber(UNITS_GetSeed(*ppItem), nMaxStack - nMinStack);
#line 1734 "D2Game\\src\\Items\\Items.cpp"
        D2_ASSERT(nQuantity >= 0);
        nQuantity = nQuantity < 1 ? 1 : nQuantity;

        if (pItemDrop && pItemDrop->nQtyOverride > 0)
        {
            nQuantity = pItemDrop->nQtyOverride;
        }

        sub_00000001402F7940(*ppItem, 70, nQuantity, 0);
    }
    else
    {
#line 1744 "D2Game\\src\\Items\\Items.cpp"
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(*ppItem, __FILE__, __LINE__));
#line 1745 "D2Game\\src\\Items\\Items.cpp"
        D2_ASSERT(pItemsTxtRecord);

        if (ITEMS_CheckItemTypeId(*ppItem, 50))
        {
            sub_00000001402F7940(*ppItem, 20, pItemsTxtRecord->nBlock, 0);
            sub_00000001402F7940(*ppItem, 67, -pItemsTxtRecord->dwSpeed, 0);
            const unsigned int nDurability = pItemsTxtRecord->nDurability;
            sub_00000001402F7940(*ppItem, 72, D2_MinU(SEED_RollLimitedRandomNumber(UNITS_GetSeed(*ppItem), nDurability >> 1) + (nDurability >> 1), 255), 0);
            sub_00000001402F7940(*ppItem, 73, D2_MinU(nDurability, 255), 0);
            sub_0000000140442900(*ppItem);
        }
        else if (ITEMS_CheckItemTypeId(*ppItem, 45))
        {
            if (ITEMS_CheckIfStackable(*ppItem))
            {
                const int nMinStack = ITEMS_GetMinStack(*ppItem);
                const int nMaxStack = sub_00000001403719E0(*ppItem);
                unsigned int nQuantity = SEED_RollLimitedRandomNumber(UNITS_GetSeed(*ppItem), nMaxStack - nMinStack) + nMinStack;
                if (pItemDrop && pItemDrop->nQtyOverride > 0)
                {
                    nQuantity = pItemDrop->nQtyOverride;
                }

                if (nQuantity < 1)
                {
                    nQuantity = 1;
                }

                if (ITEMS_IsMagSetRarUniCrfOrTmp(*ppItem))
                {
                    nQuantity = 1;
                }

                sub_00000001402F7940(*ppItem, 70, nQuantity, 0);
            }

            const unsigned int nDurability = pItemsTxtRecord->nDurability;
            sub_00000001402F7940(*ppItem, 72, D2_MinU(SEED_RollLimitedRandomNumber(UNITS_GetSeed(*ppItem), nDurability >> 1) + (nDurability >> 1), 255), 0);
            sub_00000001402F7940(*ppItem, 73, D2_MinU(nDurability, 255), 0);
            sub_0000000140442A00(*ppItem);
            sub_00000001402F7940(*ppItem, 68, -pItemsTxtRecord->dwSpeed, 0);
        }
        else
        {
            if (ITEMS_CheckIfStackable(*ppItem))
            {
                const int nMinStack = ITEMS_GetMinStack(*ppItem);
                const int nMaxStack = sub_00000001403719E0(*ppItem);
                int nSpawnStack = ITEMS_GetSpawnStack(*ppItem);
                if (nSpawnStack < nMinStack || !nSpawnStack)
                {
                    nSpawnStack = nMinStack > nMaxStack ? nMinStack : nMaxStack;
                }

                unsigned int nQuantity = SEED_RollLimitedRandomNumber(UNITS_GetSeed(*ppItem), nSpawnStack - nMinStack) + nMinStack;
                if (pItemDrop && pItemDrop->nQtyOverride > 0)
                {
                    nQuantity = pItemDrop->nQtyOverride;
                }

                nQuantity = ITEMS_IsMagSetRarUniCrfOrTmp(*ppItem) ? 1 : nQuantity;
                nQuantity = nQuantity < 1 ? 1 : nQuantity;

                sub_00000001402F7940(*ppItem, 70, nQuantity, 0);
            }

            if (ITEMS_GetPrimaryType(*ppItem) == 11)
            {
                ITEMMODS_RollItemRowAndValue(*ppItem);
            }
        }
    }

    ITEMS_RollVarInvGfx(*ppItem);

    int nResult = 1;
    if (bQuestItem && pItemDrop)
    {
        nResult = sub_0000000140442D60(pGame, ppItem, pItemDrop);

#line 1832 "D2Game\\src\\Items\\Items.cpp"
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(*ppItem, __FILE__, __LINE__));
        if (pItemsTxtRecord && pItemsTxtRecord->nQuest && pItemsTxtRecord->nQuestDiffCheck)
        {
            D2StatListStrc* pStatList = sub_00000001402F5B80(*ppItem, 0, 0x40);
            if (!pStatList)
            {
#line 1838 "D2Game\\src\\Items\\Items.cpp"
                pStatList = STATLIST_AllocStatList(0x40, 0, 4, UNITS_GetUnitId(*ppItem, __FILE__, __LINE__));
                STATLIST_MergeStatLists(*ppItem, pStatList, 1);
            }

            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 356, pGame->nDifficulty, 0);
            ITEMS_SetItemFlag(*ppItem, 0x10, 1);
        }
    }

    return nResult;
}
