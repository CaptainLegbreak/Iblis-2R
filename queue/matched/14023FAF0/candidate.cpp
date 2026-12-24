// Non-original inventory/equipped slot prefix; current output sentinel is preserved.
struct Unit;
struct Inventory
{
    unsigned signature;
};
struct Slots
{
    Unit* slots[6];
};
struct Grid
{
    char pad[0x18];
    Slots* slots;
};
struct GridInfo;
extern GridInfo g_GridInfo;                                 // 0x00000001418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110
int sub_0000000140241B30(Unit*, Inventory*, unsigned char); // 0x0000000140241B30
// 0x000000014023FAF0
void sub_000000014023FAF0(Unit* player, Inventory* inventory, Unit** output, unsigned slot)
{ Unit** k_output = output;
    if (!inventory)
        return;
    if (inventory->signature != 0x1020304 || *k_output || slot > 12)
        return;
    auto grid = INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);
    if (!grid)
        return;
    int& paired = *(int*)&output; paired = sub_0000000140241B30(player, inventory, 1) == 2;
    if (slot == 4)
    {
        if (paired)
            *k_output = grid->slots->slots[5];
    }
    else if (slot == 5)
    {
        if (paired)
            *k_output = grid->slots->slots[4];
    }
}
