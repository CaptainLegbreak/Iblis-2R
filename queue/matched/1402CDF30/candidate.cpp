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

struct Args_1402CDF30
{
    int n0;
    int nCount;   // 0x04
};

void sub_0000000140272C80(Unit* item, int requested);   // 0x0000000140272C80

// Marks an item's data with flag 0x800 and applies the requested count to it.
// 0x00000001402CDF30
int sub_00000001402CDF30(void* pArg1, void* pArg2, void* pArg3, Unit* pUnit, Args_1402CDF30* pArgs)
{
    D2_ASSERT(pArgs);
    if (pUnit && pUnit->type == 4 && pUnit->data)
        pUnit->data->flags |= 0x800;
    sub_0000000140272C80(pUnit, pArgs->nCount);
    return 1;
}
