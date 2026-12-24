#include <cstring>
// Non-original DWORD equality capture preserves the observed optional record-byte phi.
// Non-original minimal inventory/item-link prefix; ordinary iterator follows the actual embedded link accessor.
struct Unit;
struct Link
{
    char p[0x10];
    Unit* next;
};
struct ItemData
{
    char p[0xa0];
    Link link;
};
struct Unit
{
    int type, classId;
    char p8[8];
    ItemData* item;
    char p18[0x1a5];
    unsigned char tableIndex;
};
struct Inventory_140311CD0
{
    unsigned signature;
    char p4[0xc];
    Unit* first;
};
struct Client;
struct Record_140214DE0
{
    char p[0x147];
    unsigned char hasInventory;
    char tail[0x78];
};
Record_140214DE0* sub_0000000140214DE0(unsigned char p0, unsigned int p1);   // 0x0000000140214DE0
void* sub_0000000140236970(Unit*);                          // 0x0000000140236970
// iblis: differs same unit prefix as canonical getter.
void sub_0000000140312060(Client*, Unit*, Unit*, unsigned char, int, int); // 0x0000000140312060
inline Link* ItemLink(Unit* p)
{
    if (!p || p->type != 4 || !p->item)
        return nullptr;
    return &p->item->link;
}
// 0x0000000140311CD0
int sub_0000000140311CD0(Client* client, Unit* item, int flags)
{
    if (!item || item->type != 4)
        return 0;
    auto record = sub_0000000140214DE0(item->tableIndex, (unsigned int)item->classId);
    int hasInventory = !(record) ? 0 : record->hasInventory;
    int zero = 0;
    if (memcmp(&hasInventory, &zero, 4) == 0 || (flags & 0x20))
        return 0;
    auto inventory = (Inventory_140311CD0*)sub_0000000140236970(item);
    if (!inventory)
        return 0;
    if (inventory->signature == 0x1020304)
    {
        for (auto current = inventory->first; current;)
        {
            auto selected = current;
            if (current->type != 4)
                selected = nullptr;
            flags |= 8;
            sub_0000000140312060(client, item, selected, 0x12, flags, 0);
            auto link = ItemLink(current);
            if (!link)
                break;
            current = link->next;
        }
    }
    return 1;
}
