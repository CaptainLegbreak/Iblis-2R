// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x4E];
    unsigned short an56[1];                 // 0x4E
};

int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50

// 0x0000000140A3FCB0
unsigned short sub_0000000140A3FCB0(UNIT* hItem, int nArg2)
{
#line 581 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
#line 588 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->an56[nArg2];
}
