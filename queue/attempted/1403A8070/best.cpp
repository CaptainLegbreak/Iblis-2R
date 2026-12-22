#include "D2Assert.h"

struct D2UnitStrc;

struct D2ItemLinkStrc
{
    char pad00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};

struct D2ItemDataStrc
{
    char pad00[0xA0];
    D2ItemLinkStrc tLink;                   // 0xA0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[4];
    unsigned int id;                        // 0x08
    char pad0C[4];
    D2ItemDataStrc* pItemData;              // 0x10
    char pad18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2CorpseStrc
{
    int nUnused;                            // 0x00
    unsigned int nUnitId;                   // 0x04
    char pad08[8];
    D2CorpseStrc* pNext;                    // 0x10
};

struct D2InventoryStrc
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x0C];
    D2UnitStrc* pFirstItem;                 // 0x10
    char pad18[0x34];
    unsigned int nItemCount;                // 0x4C
    D2CorpseStrc* pFirstCorpse;             // 0x50
};

struct D2GameStrc
{
    char pad0000[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260

inline D2InventoryStrc* GetInventory(D2UnitStrc* pUnit)
{
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    if (!pInventory || pInventory->nMagic != 0x1020304)
        return nullptr;
    return pInventory;
}

inline D2UnitStrc* UnitIsItem(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 4 ? pUnit : nullptr;
}

inline D2UnitStrc* GetNextItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return nullptr;
    D2ItemLinkStrc* pLink = &pItem->pItemData->tLink;
    if (!pLink)
        return nullptr;
    return pLink->pNextItem;
}

inline D2UnitStrc* GetPlayer(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(0, pGame, nUnitId);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

// Gives the id of the item at a 1-based position, counting the unit's own items first and then the items on each of
// its corpses; -1 when there is none.
// 0x00000001403A8070
int sub_00000001403A8070(D2GameStrc* pGame, D2UnitStrc* pUnit, int nIndex)
{
    D2InventoryStrc* pInventory = GetInventory(pUnit);
    if (!pInventory)
        return -1;
    int nCount = 1;
    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; ++nCount)
    {
        D2UnitStrc* pFound = UnitIsItem(pItem);
        pItem = GetNextItem(pItem);
        if (nCount == nIndex)
            return pFound ? pFound->id : -1;
    }
    for (D2CorpseStrc* pCorpse = pInventory->pFirstCorpse; pCorpse; pCorpse = pCorpse->pNext)
    {
        D2UnitStrc* pPlayer = GetPlayer(pGame, pCorpse->nUnitId);
        if (!pPlayer)
            continue;
        D2InventoryStrc* pCorpseInventory = GetInventory(pPlayer);
        if (!pCorpseInventory || !pCorpseInventory->nItemCount)
            continue;
        for (D2UnitStrc* pItem = pCorpseInventory->pFirstItem; pItem; ++nCount)
        {
            D2UnitStrc* pFound = UnitIsItem(pItem);
            pItem = GetNextItem(pItem);
            if (nCount == nIndex)
                return pFound ? pFound->id : -1;
        }
    }
    return -1;
}
