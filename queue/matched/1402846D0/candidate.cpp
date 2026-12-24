#include "D2Assert.h"

struct ItemData {
    unsigned char reserved[24];
    unsigned int flags;
};
struct Unit {
    int type;
    int classId;
    unsigned char padding[8];
    ItemData* data;
};

struct Args_1402846D0
{
    int n0;
    int nCount;   // 0x04
};

void sub_000000014022BFB0(Unit* item, int requested);   // 0x000000014022BFB0

// Marks an item's data with flag 0x800 and applies the requested count to it.
// 0x00000001402846D0
int sub_00000001402846D0(void* pArg1, void* pArg2, void* pArg3, Unit* pUnit, Args_1402846D0* pArgs)
{
    D2_ASSERT(pArgs);
    if (pUnit && pUnit->type == 4 && pUnit->data)
        pUnit->data->flags |= 0x800;
    sub_000000014022BFB0(pUnit, pArgs->nCount);
    return 1;
}
