// 0x0000000140290410  lane 2r-djd1
// Returns the unit in body-location grid slot 4 (for type 5) or slot 5 (any other type) of an inventory, or null
// when the inventory is missing or invalid.
struct Unit;
struct Inventory {
    unsigned int signature;
};
struct Grid {
    unsigned char reserved[24];
    Unit** slots;
};
struct GridInfo;
extern GridInfo g_0000000141995918;   // 0x0000000141995918
Grid* sub_0000000140285100(Inventory*, int, GridInfo*);   // 0x0000000140285100

inline Unit* GetGridSlot(Inventory* inventory, int slot)
{
    if (!inventory || inventory->signature != 0x01020304)
        return nullptr;
    Grid* grid = sub_0000000140285100(inventory, 0, &g_0000000141995918);
    if (!grid)
        return nullptr;
    return grid->slots[slot];
}

// 0x0000000140290410
Unit* sub_0000000140290410(Inventory* inventory, int type)
{
    int slot = 5;
    if (type == 5)
        slot = 4;
    return GetGridSlot(inventory, slot);
}
