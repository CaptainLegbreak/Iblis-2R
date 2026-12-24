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
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Record_140214DE0
{
    char unk0x000[0x124];
    unsigned char nBodyLoc;                 // 0x124
};

bool sub_0000000140239C30(Unit* pUnit);   // 0x0000000140239C30
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
Unit* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nBodyLoc);   // 0x000000014023FD90
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void sub_000000014023CC80(Unit* pUnit, Unit* pItem);   // 0x000000014023CC80
int sub_00000001404260D0(Unit* pUnit, Unit* pItem);   // 0x00000001404260D0
struct Unit_14023D4E0;
int sub_000000014023D330(Unit_14023D4E0* pUnit);   // 0x000000014023D330
void* Weapon(void* pUnit);   // 0x000000014023B720

inline unsigned char ITEMS_GetBodyLoc(Unit* pItem)
{
    D2_ASSERT(pItem->type == 4);
    Record_140214DE0* pItemsTxt = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->kind);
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
    Unit* pWeapon = sub_000000014023FBB0(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        Unit* pItem = pGrid->slots[i];
        if (!pItem)
            continue;
        const int nItemType = sub_000000014022D2B0(pItem->nItemsTxtVersion, pItem->kind);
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
// 0x0000000140426320
int sub_0000000140426320(Unit* pUnit)
{
    int nResult;
    if (sub_0000000140239C30(pUnit))
    {
        Inventory* pInventory = reinterpret_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit)));
        Unit* pFirst = INVENTORY_GetMainWeapon(pInventory);
        Unit* pSecond = INVENTORY_GetCompositItem(pInventory, 6);
        sub_000000014023CC80(pUnit, pFirst);
        nResult = sub_00000001404260D0(pUnit, pFirst);
        sub_000000014023CC80(pUnit, pSecond);
        nResult = (nResult + sub_00000001404260D0(pUnit, pSecond) + 1) / 2;
        if (sub_000000014023D330(reinterpret_cast<Unit_14023D4E0*>(pUnit)))
            sub_000000014023CC80(pUnit, reinterpret_cast<Unit*>(Weapon(reinterpret_cast<void*>(pUnit))));
    }
    else
    {
        nResult = sub_00000001404260D0(pUnit, reinterpret_cast<Unit*>(Weapon(reinterpret_cast<void*>(pUnit))));
    }
    return nResult;
}
