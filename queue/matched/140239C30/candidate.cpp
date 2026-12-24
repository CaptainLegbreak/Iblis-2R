#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct ItemData_140239C30
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct Unit
{
    int type;                               // 0x000
    int kind;                               // 0x004
    char unk0x08[0x08];
    ItemData_140239C30* pItemData;          // 0x010
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Grid
{
    char pad[0x18];
    Unit** slots;                           // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Record_140214DE0
{
    char unk0x000[0x124];
    unsigned char nBodyLoc;                 // 0x124
};

void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
Unit* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nBodyLoc);   // 0x000000014023FD90
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int IsA(void* pItem, int nType);   // 0x000000014022CD00

inline int ITEMS_CheckItemFlag(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_CanBeEquipped(Unit* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

inline unsigned char ITEMS_GetBodyLoc(Unit* pItem)
{
    D2_ASSERT(pItem->type == 4);
    Record_140214DE0* pItemsTxt = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->kind);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nBodyLoc;
}

// non-original: reading the comparison back through a reference only settles which registers the search loop takes; a local, an
// inline helper and a bool were tried first.
__forceinline int HoldFlag(bool bFlag)
{
    int nValue = bFlag;
    int& nHeld = nValue;
    return nHeld;
}

inline Unit* INVENTORY_GetMainWeapon(Inventory* pInventory)
{
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    Unit* pWeapon = sub_000000014023FBB0(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        Unit* pItem = pGrid->slots[i];
        if (!pItem)
            continue;
        const int nItemType = sub_000000014022D2B0(pItem->nItemsTxtVersion, pItem->kind);
        if (nItemType == 2 || nItemType == 3 || nItemType == 12)
        {
            if (HoldFlag(pItem == pWeapon))
                return pItem;
        }
        else
        {
            if (ITEMS_GetBodyLoc(pItem) == 5)
                return pItem;
        }
    }
    return nullptr;
}

inline int IsUsableClaw(Unit* pItem)
{
    return pItem && IsA(pItem, 46) && ITEMS_CanBeEquipped(pItem);
}

// Whether the unit holds a usable weapon of item type 46 in either hand.
// 0x0000000140239C30
bool sub_0000000140239C30(Unit* pUnit)
{
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pUnit);
    if (pInventory)
    {
    Unit* pSecond = INVENTORY_GetCompositItem(pInventory, 6);
    Unit* pFirst = INVENTORY_GetMainWeapon(pInventory);
    if (IsUsableClaw(pSecond) && IsUsableClaw(pFirst))
        return true;
    }
    return false;
}
