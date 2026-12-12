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
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
void sub_0000000140284D40(Unit*); // 0x140284D40
void sub_000000014027E470(Unit*, int); // 0x14027E470
void sub_000000014027E4E0(Unit*, int); // 0x14027E4E0

// 0x140286E80
void sub_0000000140286E80(Inventory* inventory, Unit* item)
{
    if (!inventory || inventory->signature != 0x01020304)
        return;
    if (!item) {
        Unit* cursor = inventory->cursor;
        if (cursor && cursor->type == 4 && cursor->data && &cursor->data->link)
            sub_0000000140284D40(cursor);
        return;
    }
    sub_000000014027E470(item, 0);
    sub_000000014027E4E0(item, 0);
    if (item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link) {
            inventory->cursor = item;
            link->inventory = inventory;
        }
    }
}
