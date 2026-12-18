// LootFilterRuleSummaryListItem.cpp: hands the value to 0x140882DA0 on the item's element at +0x830 (verified; does
// nothing without it).
#include "D2Assert.h"

struct sub_0000000140882D40_Object;

struct sub_000000014149FBD0_Item
{
    char _unk0x000[0x830];
    sub_0000000140882D40_Object* p830;               // +0x830
};

void sub_0000000140882DA0(sub_0000000140882D40_Object* pObject, unsigned char nValue);   // 0x0000000140882DA0

// 0x000000014149FBD0
void sub_000000014149FBD0(sub_000000014149FBD0_Item* pItem, unsigned char nValue)
{
    sub_0000000140882D40_Object* pElement = pItem->p830;
#line 175 "D2Client\\src\\UI\\Widgets\\LootFilterRuleSummaryListItem.cpp"
    D2_VERIFY(pElement);

    sub_0000000140882DA0(pElement, nValue);
}
