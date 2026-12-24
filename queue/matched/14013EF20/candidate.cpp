struct Inventory;
struct ItemLink {
    Inventory* inventory;
};
struct ItemData {
    unsigned char reserved[160];
    ItemLink link;
};
struct Unit {
    int type;
    unsigned char reserved[12];
    ItemData* data;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970
void sub_000000014023DD50(Unit*); // 0x14023DD50
void sub_000000014013F110(Inventory*, Unit*); // 0x14013F110

// 0x14013EF20
void sub_000000014013EF20(Unit* item)
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    if (!player || !item)
        return;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
    if (inventory && item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link && link->inventory == inventory)
            sub_000000014023DD50(item);
    }
    sub_000000014013F110(inventory, item);
}
