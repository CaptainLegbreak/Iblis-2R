// Items.cpp: the pointer at +0xD0 of the item's data, asserting the item.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2ItemDataStrc
{
    char _unk0x00[0xD0];
    void* pD0;                                       // +0xD0
};

D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500

// 0x000000014036CAF0
void* sub_000000014036CAF0(D2UnitStrc* pItem)
{
#line 303 "D2Common\\src\\Items\\Items.cpp"
    D2_ASSERT(pItem);
    return ITEMS_GetItemData(pItem)->pD0;
}
