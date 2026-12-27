// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct Registry_1409A3300;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x5F];
    unsigned char n67;                      // 0x5F
};

void sub_00000001404853B0(Registry_1409A3300*, void*);   // 0x00000001404853B0
int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50

// 0x0000000140A44290
void sub_0000000140A44290(UNIT* hItem, void* pArg2)
{
#line 1097 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    ItemData* ptItemData = UnitGetItemData(hItem);
#line 1104 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(ptItemData);
    if (!ptItemData)
        return;
    sub_00000001404853B0((Registry_1409A3300*)(&ptItemData->n67), pArg2);
}
