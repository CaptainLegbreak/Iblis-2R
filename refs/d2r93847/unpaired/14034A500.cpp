#include "D2Assert.h"

struct D2ItemDataStrc;
struct D2UnitStrc
{
    unsigned char padding[0x10];
    D2ItemDataStrc* pItemData;
};

// 0x000000014034A500
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
#line 781 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pItem);
    return pItem->pItemData;
}

