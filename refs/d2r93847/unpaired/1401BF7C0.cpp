// 0x00000001401BF7C0  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Applies one rule of the list by index; an index out of range asserts and fails.
#include "D2Assert.h"

struct LootFilterRuleEntry
{
    char _unk0x000[0x108];
};

struct LootFilterRuleList
{
    LootFilterRuleEntry* pEntries;                     // +0x00
    unsigned long long nCount;                         // +0x08
};

void sub_00000001401C1C00_Apply(LootFilterRuleList* pList, LootFilterRuleEntry* pEntry);   // 0x00000001401C1C00

// 0x00000001401BF7C0
bool sub_00000001401BF7C0_ApplyRule(LootFilterRuleList* pList, unsigned long long nIndex)
{
#line 350 "D2Client\\src\\UI\\LootFilter.cpp"
    D2_VERIFY(nIndex < pList->nCount, false);

    sub_00000001401C1C00_Apply(pList, &pList->pEntries[nIndex]);
    return true;
}
