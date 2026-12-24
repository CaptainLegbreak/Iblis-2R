// Returns the item data's int at +0x0C (its setter is 0x14022CFE0).
#include "D2Assert.h"

struct ItemData {
    unsigned char reserved[12];
    int nUnk0C;
};

struct Unit {
    int type;
    unsigned char reserved[12];
    ItemData* data;
};

// 0x000000014022D060
int sub_000000014022D060(Unit* item)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    return item->data->nUnk0C;
}
