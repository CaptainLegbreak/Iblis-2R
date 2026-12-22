struct Unit;
struct Inventory {
    unsigned int signature;
};
struct Grid {
    unsigned char reserved[24];
    Unit** slots;
};
struct GridInfo;
extern GridInfo g_BeltGridInfo; // 0x141995930
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100

void* GetPlayerData(Unit*); // 0x14027D6D0


Unit* sub_000000014006DD30(int, int); // 0x14006DD30
struct ItemWidget {
    unsigned char reserved[1476];
    int unitId;
    int unitType;
    unsigned char padding[12];
    int slot;
};

// 0x1401DD180
Unit* sub_00000001401DD180(ItemWidget* widget, int* index)
{
    int slot = *index;
    if (widget->unitId == -1 && widget->unitType == 6)
        return nullptr;
    Unit* unit = sub_000000014006DD30(widget->unitId, widget->unitType);
    if (!unit || slot < 0)
        return nullptr;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(unit));
    if (!inventory || inventory->signature != 0x01020304)
        return nullptr;
    Grid* grid = sub_0000000140285100(inventory, 1, (const Info*)&g_BeltGridInfo);
    return grid && slot < 16 ? grid->slots[slot] : nullptr;
}
