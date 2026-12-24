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
bool sub_000000014022C110(Unit*, int); // 0x14022C110

// 0x14022C530
bool sub_000000014022C530(Unit* player, int type, Unit* exclude)
{
    if (!player)
        return false;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
    if (!inventory)
        return false;
    for (long long slot = 1; slot < 13; ++slot) {
        if (inventory->signature != 0x01020304 || static_cast<unsigned long long>(slot) > 12)
            continue;
        Grid* grid = INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);
        if (!grid)
            continue;
        Unit* item = grid->slots[slot];
        if (item && item != exclude && sub_000000014022C110(item, type))
            return true;
    }
    return false;
}
