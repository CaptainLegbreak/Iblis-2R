// iblis: std:c++17
// 0x0000000140442680  Source/D2Game/Items/Items.cpp
// Based on Iblis-Codex ITEMS_ResetToSuperiorQuality and ITEMS_ClearAffixesAndFileIndex (Source/D2Game/ITEMS/Items.cpp):
// clears the item's affixes and file index, reseeds it, rerolls its quality as superior (3) and rolls the superior
// record. D2R passes the game first (unused here).
struct D2GameStrc;
struct D2UnitStrc;
struct D2SeedStrc;
struct D2DynamicPathStrc;

struct D2ItemDropStrc
{
    char _unk0x00[0x40];
    int nQuality;                                    // +0x40
};

void sub_000000014036DB40(D2UnitStrc* pItem, short nPrefix, int nIndex);   // 0x000000014036DB40
void sub_000000014036DBE0(D2UnitStrc* pItem, short nSuffix, int nIndex);   // 0x000000014036DBE0
void sub_000000014036E030(D2UnitStrc* pItem, int nRarePrefix);   // 0x000000014036E030
void sub_000000014036E0B0(D2UnitStrc* pItem, int nRareSuffix);   // 0x000000014036E0B0
void ITEMS_SetItemRow(D2UnitStrc* pItem, int nRow);   // 0x000000014036DC80
void sub_000000014036DD10(D2UnitStrc* pItem, unsigned int nSeed);   // 0x000000014036DD10
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem);   // 0x000000014036CC80
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
int ITEMS_RollItemQuality(D2UnitStrc* pItem, D2ItemDropStrc* pDrop);   // 0x0000000140444200
void sub_000000014036DDA0(D2UnitStrc* pItem, int nQuality);   // 0x000000014036DDA0
int PATH_GetPrecisionX(const D2DynamicPathStrc* pPath); // 0x00000001402EF880
int ITEMS_RollSuperiorItem(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058A5A0

static inline void ITEMS_ClearAffixesAndFileIndex(D2UnitStrc** ppItem)
{
    for (int i = 0; i < 3; i += 1)
    {
        sub_000000014036DB40(*ppItem, 0, i);
        sub_000000014036DBE0(*ppItem, 0, i);
    }

    sub_000000014036E030(*ppItem, 0);
    sub_000000014036E0B0(*ppItem, 0);
    ITEMS_SetItemRow(*ppItem, -1);
}

// 0x0000000140442680
int ITEMS_ResetToSuperiorQuality(D2GameStrc* pGame, D2ItemDropStrc* pItemDrop, D2UnitStrc** ppItem, unsigned int* pLowSeed)
{
    ITEMS_ClearAffixesAndFileIndex(ppItem);
    sub_000000014036DD10(*ppItem, *pLowSeed);
    const unsigned int nLowSeed = *pLowSeed;
    D2SeedStrc* pSeed = ITEMS_GetItemSeed(*ppItem);
    sub_0000000140367110(pSeed, nLowSeed);
    ITEMS_RollItemQuality(*ppItem, pItemDrop);
    sub_000000014036DDA0(*ppItem, 3);
    pItemDrop->nQuality = 3;
    // 0x1402EF880 is the folded first-dword getter: the seed's low half.
    *pLowSeed = PATH_GetPrecisionX(reinterpret_cast<const D2DynamicPathStrc*>(ITEMS_GetItemSeed(*ppItem)));
    return ITEMS_RollSuperiorItem(*ppItem, pItemDrop);
}
