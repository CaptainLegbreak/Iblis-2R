struct Unit;
struct Inventory {
    unsigned int signature;
};
struct Grid {
    unsigned char reserved[24];
    Unit** slots;
};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x1418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110

void* GetPlayerData(Unit*); // 0x140236970


Unit* sub_0000000140067470(int, int); // 0x140067470
struct ItemWidget {
    unsigned char reserved[1476];
    int unitId;
    int unitType;
    unsigned char padding[12];
    int slot;
};

// 0x1401DA350
Unit* sub_00000001401DA350(ItemWidget* widget)
{
    if (widget->unitId == -1 && widget->unitType == 6)
        return nullptr;
    Unit* unit = sub_0000000140067470(widget->unitId, widget->unitType);
    if (!unit)
        return nullptr;
    int slot = widget->slot;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
    if (!inventory || inventory->signature != 0x01020304 || static_cast<unsigned int>(slot) > 12)
        return nullptr;
    Grid* grid = INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);
    return grid ? grid->slots[slot] : nullptr;
}
