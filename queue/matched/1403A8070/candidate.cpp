#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2InventoryStrc
{
    int dwSignature;                            // 0x00
    char p04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char p18[0x34];
    unsigned int nItemCount;                // 0x4C
    struct D2CorpseStrc* pFirstCorpse;      // 0x50
};
struct D2CorpseStrc
{
    int nUnk00;                             // 0x00
    unsigned int nUnitId;                   // 0x04
    int nUnk08;                             // 0x08
    D2CorpseStrc* pNext;                    // 0x10
};
struct D2ItemLinkStrc
{
    void* pOwner;                           // 0x00
    D2UnitStrc* pPrevItem;                  // 0x08
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char p00[0xA0];
    D2ItemLinkStrc tExtraData;                  // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2ItemDataStrc* pItemData;              // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline D2UnitStrc* CheckItem(D2UnitStrc* pItem)
{
    return pItem->dwUnitType != 4 ? nullptr : pItem;
}

inline D2ItemLinkStrc* GetExtraData(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData ? &pItem->pItemData->tExtraData : nullptr;
}

inline D2UnitStrc* GetNextItem(D2UnitStrc* pItem)
{
    D2ItemLinkStrc* pLink = GetExtraData(pItem);
    return pLink ? pLink->pNextItem : nullptr;
}

inline D2InventoryStrc* CheckInventory(D2InventoryStrc* p)
{
    return p && p->dwSignature == 0x1020304 ? p : nullptr;
}

inline D2UnitStrc* GetFirstItem(D2InventoryStrc* p)
{
    return CheckInventory(p) ? p->pFirstItem : nullptr;
}

inline int GetId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline int GetCorpseId(D2CorpseStrc* pCorpse)
{
    return pCorpse ? pCorpse->nUnitId : -1;
}

// Returns the id of a player's nth item, counting the items in the inventory first and then those on the player's corpses.
// 0x00000001403A8070
int sub_00000001403A8070(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nIndex)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pPlayer));
    if (!pInventory)
        return -1;
    int i = 1;
    if (pInventory->dwSignature != 0x1020304)
        return -1;
    D2UnitStrc* pNext;
    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; pItem = pNext)
    {
        D2UnitStrc* pThis = CheckItem(pItem);
        pNext = GetNextItem(pItem);
        if (i == nIndex)
            return GetId(pThis);
        ++i;
    }
    for (D2CorpseStrc* pCorpse = pInventory->pFirstCorpse; pCorpse; pCorpse = pCorpse->pNext)
    {
        D2UnitStrc* pUnit = FindUnit(pGame, 0, GetCorpseId(pCorpse));
        if (!pUnit)
            continue;
        D2InventoryStrc* p = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pUnit));
        if (!CheckInventory(p) || p->nItemCount <= 0)
            continue;
        for (D2UnitStrc* pItem = p->pFirstItem; pItem; pItem = pNext)
        {
            D2UnitStrc* pThis = CheckItem(pItem);
            pNext = GetNextItem(pItem);
            if (i == nIndex)
                return GetId(pThis);
            ++i;
        }
    }
    return -1;
}
