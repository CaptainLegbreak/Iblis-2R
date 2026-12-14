// Sets the item data's int at +0x0C (its getter is 0x140273CC0).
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

// 0x0000000140273C40
void sub_0000000140273C40(Unit* item, int nValue)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->nUnk0C = nValue;
}
