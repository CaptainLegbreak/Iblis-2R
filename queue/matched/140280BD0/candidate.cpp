#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct ItemData_140280BD0
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct Unit
{
    int type;                               // 0x000
    int kind;                               // 0x004
    char unk0x08[0x08];
    ItemData_140280BD0* pItemData;          // 0x010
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
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Record_14025BCE0
{
    char unk0x000[0x124];
    unsigned char nBodyLoc;                 // 0x124
};

void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100
Unit* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
Unit* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nBodyLoc);   // 0x0000000140286D50
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int IsA(void* pItem, int nType);   // 0x0000000140273980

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
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->kind);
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
    Unit* pWeapon = sub_0000000140286B70(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        Unit* pItem = pGrid->slots[i];
        if (!pItem)
            continue;
        const int nItemType = sub_0000000140273EC0(pItem->nItemsTxtVersion, pItem->kind);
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
// 0x0000000140280BD0
bool sub_0000000140280BD0(Unit* pUnit)
{
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pUnit);
    if (pInventory)
    {
    Unit* pSecond = INVENTORY_GetCompositItem(pInventory, 6);
    Unit* pFirst = INVENTORY_GetMainWeapon(pInventory);
    if (IsUsableClaw(pSecond) && IsUsableClaw(pFirst))
        return true;
    }
    return false;
}
