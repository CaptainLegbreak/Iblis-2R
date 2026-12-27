// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct UNIT;
struct ItemData
{
    char _unk0x00[0xD0];
    void* pD8;                              // 0xD0
};

ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50

// 0x0000000140A44C70
void* sub_0000000140A44C70(UNIT* hUnit)
{
#line 303 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(hUnit);
    ItemData* pLocal1 = UnitGetItemData(hUnit);
    return pLocal1->pD8;
}
