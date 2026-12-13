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

// Returns the item's 16-bit value at item data +0x40 (likely the item format/version word).
// 0x0000000140275C80
unsigned short sub_0000000140275C80(Unit* item)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    return item->data->nWord40;
}
