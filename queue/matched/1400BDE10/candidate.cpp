struct Unit;
struct Inventory { unsigned signature; };
struct Grid { char pad00[0x18]; Unit** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918

int sub_000000014026E900(Unit* pItem, Unit* pUnit, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7);   // 0x000000014026E900
int sub_000000014026E350(Unit* item);   // 0x000000014026E350
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs takes the generic unit type used here
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
int IsA(void*, int);   // 0x0000000140273980
bool sub_0000000140273260(Unit* pUnit, Unit* pItem, int nArg3);   // 0x0000000140273260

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
// 0x00000001400BDE10
int sub_00000001400BDE10(Unit* pUnit, Unit* pItem)
{
    int bResult = sub_000000014026E900(pItem, pUnit, nullptr, nullptr, nullptr, nullptr, 0);
    if (bResult)
    {
        if (sub_000000014026E350(pItem))
        {
            Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pUnit);
            Unit* pOther = GetLeftHandItem(pInventory);
            if (pOther == pItem)
                pOther = GetRightHandItem(pInventory);
            if (!pOther || !IsA(pOther, sub_000000014026E350(pItem)))
                bResult = 0;
        }
        if (sub_0000000140273260(pUnit, pItem, 0))
            bResult = 0;
    }
    return bResult;
}
