struct Unit;
struct Inventory {
    unsigned int signature;
};
struct Grid {
    unsigned char reserved[24];
    Unit** slots;
};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x141995918
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100

void* GetPlayerData(Unit*); // 0x14027D6D0
bool sub_0000000140272DF0(Unit*, int); // 0x140272DF0

// 0x1402731C0
bool sub_00000001402731C0(Unit* player, int type, Unit* exclude)
{
    if (!player)
        return false;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
    if (!inventory)
        return false;
    for (long long slot = 1; slot < 13; ++slot) {
        if (inventory->signature != 0x01020304 || static_cast<unsigned long long>(slot) > 12)
            continue;
        Grid* grid = sub_0000000140285100(inventory, 0, (const Info*)&g_GridInfo);
        if (!grid)
            continue;
        Unit* item = grid->slots[slot];
        if (item && item != exclude && sub_0000000140272DF0(item, type))
            return true;
    }
    return false;
}
