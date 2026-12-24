// Sets the item data's int at +0x0C (its getter is 0x14022D060).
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

// 0x000000014022CFE0
void sub_000000014022CFE0(Unit* item, int nValue)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->nUnk0C = nValue;
}
