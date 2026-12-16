// Sets an item's file index (the getter is 0x140273B40).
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

// 0x0000000140273BC0
void sub_0000000140273BC0(Unit* item, int fileIndex)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->fileIndex = fileIndex;
}
