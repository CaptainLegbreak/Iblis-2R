// 0x00000001402494A0  lane 2r-djd1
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
extern GridInfo g_00000001418A6950;   // 0x00000001418A6950
Grid* sub_000000014023E110(Inventory*, int, GridInfo*);   // 0x000000014023E110

inline Unit* GetGridSlot(Inventory* inventory, int slot)
{
    if (!inventory || inventory->signature != 0x01020304)
        return nullptr;
    Grid* grid = sub_000000014023E110(inventory, 0, &g_00000001418A6950);
    if (!grid)
        return nullptr;
    return grid->slots[slot];
}

// 0x00000001402494A0
Unit* sub_00000001402494A0(Inventory* inventory, int type)
{
    int slot = 5;
    if (type == 5)
        slot = 4;
    return GetGridSlot(inventory, slot);
}
