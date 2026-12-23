// From Iblis-Codex PLRSAVE2_WriteCorpsesSection (1.14d 0x005697F0, Source/D2Game/PLAYER/PlrSave2.cpp): D2R keeps only
// the search for the corpse whose items are worth the most and hands it back.
#include "D2Assert.h"

struct D2UnitStrc;
struct Link_140272F20
{
    char unk0x00[0x10];
    D2UnitStrc* pNext;                      // 0x10
};
struct ItemData_140272F20
{
    char unk0x00[0xA0];
    Link_140272F20 tLink;                   // 0xA0
};
struct D2PlayerDataStrc
{
    char unk0x00[0x40];
    void* pQuestFlags[3];                    // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x4];
    union
    {
        ItemData_140272F20* pItemData;      // 0x10
        D2PlayerDataStrc* pPlayerData;      // 0x10
    };
    char unk0x18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2CorpseStrc
{
    char unk0x00[0x4];
    unsigned int nUnitId;                   // 0x04
    char unk0x08[0x8];
    D2CorpseStrc* pNext;              // 0x10
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x34];
    unsigned int nItemCount;                // 0x4C
    D2CorpseStrc* pFirstCorpse;             // 0x50
};
struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char _unk0x105[0x212B];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

int sub_0000000140270D30(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nDifficulty, void* pQuestFlags, int nNpcId, int nMode);   // 0x0000000140270D30
int IsA(void* pItem, int nItemType);   // 0x0000000140273980
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0

// Its verified body: the link knew it leaves r8 alone.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

// SUnit.cpp, inlined by LTCG
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppUnitList)
        return nullptr;
    for (D2UnitStrc* pUnit = ppUnitList[0]; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    return nullptr;
}

// Units.cpp, inlined by LTCG
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

// Inventory.cpp, inlined by LTCG
inline Link_140272F20* ItemLink(D2UnitStrc* p)
{
    if (!p || p->dwUnitType != 4 || !p->pItemData)
        return nullptr;
    return &p->pItemData->tLink;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    Link_140272F20* pLink = ItemLink(pItem);
    return pLink ? pLink->pNext : nullptr;
}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType != 4 ? nullptr : pItem;
}

// Inventory.cpp, inlined by LTCG
inline unsigned int INVENTORY_GetUnitGUIDFromCorpse(D2CorpseStrc* pCorpse)
{
    if (pCorpse)
        return pCorpse->nUnitId;
    return -1;
}

// 0x00000001403A1B50
int PLRSAVE2_GetBestCorpse(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc** ppBestUnit)
{
    *ppBestUnit = nullptr;
    D2UnitStrc* pBestUnit = nullptr;
    unsigned int nBestValue = 0;

    D2InventoryStrc* pPlayerInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pPlayer));
    if (!pPlayerInventory)
        return 2;

    if (pPlayerInventory->dwSignature == 0x1020304)
    {
        for (D2CorpseStrc* pCorpse = pPlayerInventory->pFirstCorpse; pCorpse; pCorpse = pCorpse->pNext)
        {
            D2UnitStrc* pUnit = SUNIT_GetServerUnit(pGame, 0, INVENTORY_GetUnitGUIDFromCorpse(pCorpse));
            if (!pUnit)
                continue;
            D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pUnit));
            if (pInventory && pInventory->dwSignature == 0x1020304 && pInventory->nItemCount > 0)
            {
                unsigned int nValue = 1;
                for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; pItem = INVENTORY_GetNextItem(pItem))
                {
                    D2UnitStrc* pInvItem = INVENTORY_UnitIsItem(pItem);
                    if (!IsA(pInvItem, 4))
                    {
                        void* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestFlags[pGame->nSlot];
                        nValue += sub_0000000140270D30(pPlayer, pInvItem, 3, pQuestFlags, 0x201, 0);
                    }
                }

                if (nValue >= nBestValue)
                {
                    nBestValue = nValue;
                    pBestUnit = pUnit;
                }
            }
        }

        if (pBestUnit)
            *ppBestUnit = pBestUnit;
    }
    return 0;
}
