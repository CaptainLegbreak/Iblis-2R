// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x38];
    int n40;                                // 0x38
};

int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name

// 0x0000000140A407B0
int sub_0000000140A407B0(UNIT* pArg1)
{
    if (!pArg1 || UnitGetType(pArg1) != 4)
        return 1;
    ItemData* ptItemData = UnitGetItemData(pArg1);
#line 875 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(ptItemData);
    if (!ptItemData)
        return 1;
    if (ptItemData->n40 < 1)
        ptItemData->n40 = 1;
    return ptItemData->n40;
}
