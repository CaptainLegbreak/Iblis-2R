// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include <cstring>
#include "D2Assert.h"

enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct Object_140A40AB0;
struct UNIT;
struct Object_140A40AB0
{
    char _unk0x00[0x10];
};
#pragma pack(push, 1)
struct ItemData
{
    char _unk0x00[0x1C];
    Object_140A40AB0 t24;                   // 0x1C
    unsigned char n34;                      // 0x2C
};
#pragma pack(pop)

int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50

// 0x0000000140A40AB0
unsigned char sub_0000000140A40AB0(UNIT* hItem, Object_140A40AB0* pArg2)
{
#line 4832 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
    {
        memset(pArg2, 0, 16);
        return 0;
    }
    ItemData* ptItemData = UnitGetItemData(hItem);
#line 4839 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(ptItemData);
    if (!ptItemData)
    {
        memset(pArg2, 0, 16);
        return 0;
    }
    *pArg2 = ptItemData->t24;
    return ptItemData->n34;
}
