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
void sub_000000014023DD50(Unit*); // 0x14023DD50
void sub_0000000140237520(Unit*, int); // 0x140237520
void sub_0000000140237590(Unit*, int); // 0x140237590

// 0x14023FEC0
void sub_000000014023FEC0(Inventory* inventory, Unit* item)
{
    if (!inventory || inventory->signature != 0x01020304)
        return;
    if (!item) {
        Unit* cursor = inventory->cursor;
        if (cursor && cursor->type == 4 && cursor->data && &cursor->data->link)
            sub_000000014023DD50(cursor);
        return;
    }
    sub_0000000140237520(item, 0);
    sub_0000000140237590(item, 0);
    if (item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link) {
            inventory->cursor = item;
            link->inventory = inventory;
        }
    }
}
