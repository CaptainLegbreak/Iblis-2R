#include "D2Assert.h"

struct D2UnitStrc;
struct ItemTypeRecord
{
    char unk0x00[0x0A];
    unsigned char bodyLoc1;                 // 0x0A
    unsigned char bodyLoc2;                 // 0x0B
};
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
struct Record_140214DE0
{
    char unk0x000[0x12E];
    short wType;                            // 0x12E
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct Record_14026DE80
{
    char unk0x00[0x0C];
    int enabled;                            // 0x0C
};
Record_14026DE80* sub_000000014026DE80(unsigned char nVersion, int bExpansion, int nId);   // 0x000000014026DE80
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x10C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Info;
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nGrid, const Info* pInfo);   // 0x000000014023E110
int sub_0000000140242B60(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pOther, int nBodyLoc);   // 0x0000000140242B60
int sub_000000014023E300(Inventory* pInventory, D2UnitStrc* pItem, int nX, int nY, int nGrid, int bClient, int nUnused);   // 0x000000014023E300
// iblis: differs the same objects under the type names this unit uses
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void INVENTORY_UpdateWeaponGUIDOnInsert(Inventory* pInventory, D2UnitStrc* pItem);   // 0x0000000140241890
void sITEMSAddStatsList(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int bAllowBrokenItemStats);   // 0x00000001402CF510

// The item worn at a body location, or nullptr.
inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    if (nBodyLoc < 0 || nBodyLoc >= 13)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nBodyLoc];
}

inline int INVENTORY_PlaceItemInBodyLoc(Inventory* pInventory, D2UnitStrc* pItem, int nBodyLoc)
{
    if (!pInventory || nBodyLoc < 0 || nBodyLoc >= 13)
        return 0;
    // The last argument is never read; the original value isn't known.
    return sub_000000014023E300(pInventory, pItem, nBodyLoc, 0, 0, 0, 0);
}

inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->wType;
}

inline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nBodyLoc = nBodyLoc;
}

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nPage;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->nBodyLoc : 0;
}

// Whether the item is worn in one of the hands.
inline bool ITEMS_IsInHand(D2UnitStrc* pItem)
{
    return ITEMS_GetBodyLoc(pItem) == 4 || ITEMS_GetBodyLoc(pItem) == 5;
}

inline bool MONSTERS_CanEquip(D2UnitStrc* pMonster)
{
    if (!pMonster || pMonster->dwUnitType != 1)
        return false;
    Record_14026DE80* pRecord = sub_000000014026DE80(pMonster->tableIndex, pMonster->tableIndex != 1, pMonster->dwClassId);
    return !pRecord || !pRecord->enabled;
}

// Puts an item on a monster's body, where it goes and nothing is worn yet.
// 0x00000001402D2910
bool sub_00000001402D2910(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    D2_ASSERT(MONSTERS_CanEquip(pMonster));
    D2_ASSERT(sub_0000000140236970(pMonster));
    D2_ASSERT(pItem && pItem->dwUnitType == 4);
    D2_ASSERT(nBodyLoc >= 1 && nBodyLoc <= 10);
    D2_ASSERT(pGame);

    ItemTypeRecord* pType = sub_0000000140226B90(pItem->tableIndex, ITEMS_GetItemType(pItem));
    if (!pType || (pType->bodyLoc1 != nBodyLoc && pType->bodyLoc2 != nBodyLoc))
        return false;
    if (INVENTORY_GetItemFromBodyLoc((Inventory*)sub_0000000140236970(pMonster), nBodyLoc))
        return false;
    if (nBodyLoc == 4 || nBodyLoc == 5)
    {
        D2UnitStrc* pOther = INVENTORY_GetItemFromBodyLoc((Inventory*)sub_0000000140236970(pMonster), nBodyLoc == 5 ? 4 : 5);
        if (pOther && !sub_0000000140242B60(pMonster, pItem, pOther, nBodyLoc))
            return false;
    }
    D2_ASSERT(INVENTORY_PlaceItemInBodyLoc((Inventory*)sub_0000000140236970(pMonster), pItem, nBodyLoc));

    pItem->dwFlags &= ~2u;
    UNITS_ChangeAnimMode(pItem, 1);
    ITEMS_SetBodyLoc(pItem, nBodyLoc);
    ITEMS_SetInvPage(pItem, 0xFF);
    sub_0000000140262540(pMonster);
    SUNIT_SetUpdate(pMonster);
    if (ITEMS_IsInHand(pItem))
        INVENTORY_UpdateWeaponGUIDOnInsert((Inventory*)sub_0000000140236970(pMonster), pItem);
    sITEMSAddStatsList(pGame->nVersion, pItem, pMonster, 0);
    return true;
}
