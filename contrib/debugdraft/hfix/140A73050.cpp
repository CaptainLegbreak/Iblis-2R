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
    char _unk0x00[0xA0];
    unsigned char nA8;                      // 0xA0
};

int UnitGetType(UNIT*);   // 0x00000001409F3CD0
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name
void DebugTrace(char const*, ...);   // 0x0000000141962F20

// 0x0000000140A73050
void* ItemGetInvDataEx(UNIT* hItem, void* pArg2, int nArg3)
{
    if (!hItem)
    {
        DebugTrace((char const*)"ItemGetInvDataEx() passed nullptr item");
#line 127 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(hItem);
        return nullptr;
    }
    if (UnitGetType(hItem) != 4)
    {
        DebugTrace((char const*)"ItemGetInvDataEx() passed non-item unit");
#line 135 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
        return nullptr;
    }
    ItemData* ptItemData = UnitGetItemData(hItem);
#line 146 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(ptItemData);
    if (!ptItemData)
        return nullptr;
    return &ptItemData->nA8;
}
