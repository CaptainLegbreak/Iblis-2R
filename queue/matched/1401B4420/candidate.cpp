struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970

// 0x1401B4420
bool sub_00000001401B4420()
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    Unit* item;
    if (!player) {
        item = nullptr;
    } else {
        Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
        if (!inventory || inventory->signature != 0x01020304)
            item = nullptr;
        else
            item = inventory->cursor;
    }
    return item == nullptr;
}
