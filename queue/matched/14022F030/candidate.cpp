#include "D2Assert.h"

struct ItemData {
    unsigned char reserved[0x40];
    unsigned short nWord40;    // 0x40
};

struct Unit {
    int type;
    unsigned char reserved[12];
    ItemData* data;
};

// Sets the item's 16-bit value at item data +0x40 (likely the item format/version word).
// 0x000000014022F030
void sub_000000014022F030(Unit* item, unsigned short nValue)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->nWord40 = nValue;
}
