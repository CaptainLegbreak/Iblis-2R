#include "D2Assert.h"

struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    D2SeedStrc tSeed;                       // 0x04
    char unk0x0C[4];
    int nItemSeed;                          // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char unk0x08[0x40 - 0x08];
    int nQuality;                           // 0x40
};

void sub_00000001402E04B0(D2UnitStrc** ppItem);   // 0x00000001402E04B0
void sub_00000001402E00C0(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x00000001402E00C0
unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x000000014022EFB0
void ITEMS_AssignLegacySpecialProperties(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x00000001402DFBD0
void D2GAME_ITEMS_AssignSpecial(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x00000001402DFE80

inline void ITEMS_SetItemStartSeed(D2UnitStrc* pItem, int nSeed)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->nItemSeed = nSeed;
}
inline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tSeed;
    return nullptr;
}
inline void SEED_InitLowSeed(D2SeedStrc* pSeed, int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}
inline void ITEMS_SetItemQuality(D2UnitStrc* pItem, int nQuality)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwQualityNo = nQuality;
}

// Makes an item again from its seed, as an item of normal quality.
// 0x00000001402E0640
void sub_00000001402E0640(D2GameStrc* pGame, D2ItemDropStrc* pItemDrop, D2UnitStrc** ppItem, int nSeed)
{
    sub_00000001402E04B0(ppItem);
    ITEMS_SetItemStartSeed(*ppItem, nSeed);
    SEED_InitLowSeed(ITEMS_GetItemSeed(*ppItem), nSeed);
    sub_00000001402E00C0(*ppItem, pItemDrop);
    ITEMS_SetItemQuality(*ppItem, 2);
    pItemDrop->nQuality = 2;
    D2UnitStrc* pItem = *ppItem;
    if (ITEMS_GetItemFormat(pItem) == 0)
        ITEMS_AssignLegacySpecialProperties(pGame, pItem, pItemDrop);
    else
        D2GAME_ITEMS_AssignSpecial(nullptr, pItem, pItemDrop);   // the image sets no rcx here: the callee never reads the game
}
