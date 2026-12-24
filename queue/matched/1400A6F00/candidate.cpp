struct Unit;
struct Inventory { unsigned signature; };
struct Grid { char pad00[0x18]; Unit** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x00000001418A6950

int sub_0000000140227A70(Unit* pItem, Unit* pUnit, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7);   // 0x0000000140227A70
int sub_0000000140227450(Unit* item);   // 0x0000000140227450
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs takes the generic unit type used here
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110
int IsA(void*, int);   // 0x000000014022CD00
bool sub_000000014022C5D0(Unit* pUnit, Unit* pItem, int nArg3);   // 0x000000014022C5D0

// The equipped items in the two hand slots, or null.
inline Unit* GetLeftHandItem(Inventory* pInventory)
{
    if (!pInventory)
        return 0;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->slots[4];
}

inline Unit* GetRightHandItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[5];
    }
    return nullptr;
}

// Whether the unit can use the item: the base check, then for an item that needs a partner type, the item in the
// other hand must be of that type, and the item must not be blocked for the unit.
// 0x00000001400A6F00
int sub_00000001400A6F00(Unit* pUnit, Unit* pItem)
{
    int bResult = sub_0000000140227A70(pItem, pUnit, nullptr, nullptr, nullptr, nullptr, 0);
    if (bResult)
    {
        if (sub_0000000140227450(pItem))
        {
            Inventory* pInventory = (Inventory*)sub_0000000140236970(pUnit);
            Unit* pOther = GetLeftHandItem(pInventory);
            if (pOther == pItem)
                pOther = GetRightHandItem(pInventory);
            if (!pOther || !IsA(pOther, sub_0000000140227450(pItem)))
                bResult = 0;
        }
        if (sub_000000014022C5D0(pUnit, pItem, 0))
            bResult = 0;
    }
    return bResult;
}
