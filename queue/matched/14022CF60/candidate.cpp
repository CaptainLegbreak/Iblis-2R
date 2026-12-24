// Sets an item's file index (the getter is 0x14022CEE0).
#include "D2Assert.h"

struct ItemData {
    unsigned char reserved[52];
    int fileIndex;
};

struct Unit {
    int type;
    unsigned char reserved[12];
    ItemData* data;
};

// 0x000000014022CF60
void sub_000000014022CF60(Unit* item, int fileIndex)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->fileIndex = fileIndex;
}
