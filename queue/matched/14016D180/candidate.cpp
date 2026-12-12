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
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0
void sub_0000000140284D40(Unit*); // 0x140284D40
void sub_000000014016D370(Inventory*, Unit*); // 0x14016D370

// 0x14016D180
void sub_000000014016D180(Unit* item)
{
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    if (!player || !item)
        return;
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
    if (inventory && item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link && link->inventory == inventory)
            sub_0000000140284D40(item);
    }
    sub_000000014016D370(inventory, item);
}
