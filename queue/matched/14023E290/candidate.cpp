struct Unit;
struct Inventory {
    unsigned char reserved[16];
    Unit* first;
    Unit* last;
};
struct ItemLink {
    Inventory* inventory;
    Unit* previous;
    Unit* next;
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

// 0x14023E290
void sub_000000014023E290(Inventory* inventory, Unit* item)
{
    if (!item || item->type != 4 || !item->data)
        return;
    ItemLink* link = &item->data->link;
    if (!link)
        return;
    if (inventory->last) {
        Unit* last = inventory->last;
        ItemLink* tail = last->type == 4 && last->data ? &last->data->link : nullptr;
        if (tail)
            tail->next = item;
    } else {
        inventory->first = item;
    }
    link->previous = inventory->last;
    inventory->last = item;
    link->inventory = inventory;
}
