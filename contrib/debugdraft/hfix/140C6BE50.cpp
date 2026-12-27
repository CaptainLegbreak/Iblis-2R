// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x9C];
    unsigned char nA4;                      // 0x9C
};

int StatsGetState(UNIT*, int);   // 0x00000001409D1C80
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
void* AdvancedStashGetItem(void*, int);   // 0x0000000140C6BA90
bool sub_0000000140C6BFE0(void*);   // 0x0000000140C6BFE0

// 0x0000000140C6BE50
void* sub_0000000140C6BE50(UNIT* pArg1, int nArg2)
{
    if (!StatsGetState(pArg1, 209))
        return nullptr;
    UNIT* ptTargetItem = (UNIT*)AdvancedStashGetItem(pArg1, nArg2);
#line 3677 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(ptTargetItem);
    if (!ptTargetItem)
        return nullptr;
    if (!sub_0000000140C6BFE0(ptTargetItem))
        return nullptr;
    ItemData* pLocal1 = UnitGetItemData(ptTargetItem);
    if (pLocal1->nA4 == 99)
        return nullptr;
    pLocal1->nA4 = (unsigned char)(pLocal1->nA4 + 1);
    return ptTargetItem;
}
