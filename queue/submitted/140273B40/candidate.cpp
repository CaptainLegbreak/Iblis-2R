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

// 0x140273B40
int ITEMS_GetFileIndex(Unit* item)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    return item->data->fileIndex;
}
