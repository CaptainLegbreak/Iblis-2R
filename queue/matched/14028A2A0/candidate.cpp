#include <cstdint>

struct Unit;
struct ItemLink {
    unsigned char reserved[16];
    Unit* next;
};
struct ItemData {
    unsigned char reserved[85];
    unsigned char page;
    unsigned char padding[74];
    ItemLink link;
};
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    ItemData* data;
    unsigned char reserved[421];
    unsigned char tableIndex;
};
struct Inventory {
    unsigned int signature;
    unsigned char reserved[12];
    Unit* first;
};
struct D2ItemsTxt {
    unsigned char reserved[128];
    unsigned int dwCode;
};
void* GetPlayerData(Unit*); // 0x14027D6D0
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// 0x14028A2A0
Unit* sub_000000014028A2A0(Unit* player)
{
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
    if (!inventory || inventory->signature != 0x01020304)
        return nullptr;
    Unit* item = inventory->first;
    while (item) {
        if (item->mode == 0) {
            if (item->type != 4)
                return nullptr;
            if (item->data && item->data->page == 0) {
                D2ItemsTxt* record = ((D2ItemsTxt*)sub_000000014025BCE0(item->tableIndex, item->classId));
                if (record && record->dwCode == ' xob')
                    return item;
            }
        }
        if (item->type != 4 || !item->data)
            break;
        ItemLink* link = &item->data->link;
        if (!link)
            break;
        item = link->next;
    }
    return nullptr;
}
