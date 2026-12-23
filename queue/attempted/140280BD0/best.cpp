#include "D2Assert.h"

struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Unit
{
    int type;                               // 0x000
    int kind;                               // 0x004
    char unk0x08[0x1B5];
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

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100
Unit* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
Unit* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nBodyLoc);   // 0x0000000140286D50
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void sub_0000000140283C20(Unit* pUnit, Unit* pItem);   // 0x0000000140283C20
int sub_0000000140471860(Unit* pUnit, Unit* pItem);   // 0x0000000140471860
struct Unit_1402844D0;
int sub_0000000140284320(Unit_1402844D0* pUnit);   // 0x0000000140284320
void* Weapon(void* pUnit);   // 0x00000001402826C0

inline unsigned char ITEMS_GetBodyLoc(Unit* pItem)
{
    D2_ASSERT(pItem->type == 4);
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->kind);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nBodyLoc;
}

inline Unit* INVENTORY_GetMainWeapon(Inventory* pInventory)
{
    if (!pInventory)
        return nullptr;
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
            if (pItem == pWeapon)
                return pItem;
        }
        else if (ITEMS_GetBodyLoc(pItem) == 5)
        {
            return pItem;
        }
    }
    return nullptr;
}

// The rating of the unit's weapon, or the mean of both when it fights with two; leaves the unit on its own weapon.
// 0x0000000140280BD0
int sub_0000000140280BD0(Unit* pUnit)
{
    int nResult;
    if (sub_0000000140280BD0(pUnit))
    {
        Inventory* pInventory = reinterpret_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
        Unit* pFirst = INVENTORY_GetMainWeapon(pInventory);
        Unit* pSecond = INVENTORY_GetCompositItem(pInventory, 6);
        sub_0000000140283C20(pUnit, pFirst);
        nResult = sub_0000000140471860(pUnit, pFirst);
        sub_0000000140283C20(pUnit, pSecond);
        nResult = (nResult + sub_0000000140471860(pUnit, pSecond) + 1) / 2;
        if (sub_0000000140284320(reinterpret_cast<Unit_1402844D0*>(pUnit)))
            sub_0000000140283C20(pUnit, reinterpret_cast<Unit*>(Weapon(reinterpret_cast<void*>(pUnit))));
    }
    else
    {
        nResult = sub_0000000140471860(pUnit, reinterpret_cast<Unit*>(Weapon(reinterpret_cast<void*>(pUnit))));
    }
    return nResult;
}
