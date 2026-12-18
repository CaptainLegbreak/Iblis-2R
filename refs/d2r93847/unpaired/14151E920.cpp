// 0x000000014151E920  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter). Sort order of two entries by their records (virtual slot 10): by the word at +0x130, then the word at +0x12E.
#include "D2Assert.h"

struct LootFilterEntryRecord
{
    char _unk0x000[0x12E];
    short nSortIndex;                                // +0x12E
    short nSortGroup;                                // +0x130
};

class LootFilterRuleDetailsListEntry
{
public:
    virtual void sub_Slot00() = 0;
    virtual void sub_Slot01() = 0;
    virtual void sub_Slot02() = 0;
    virtual void sub_Slot03() = 0;
    virtual void sub_Slot04() = 0;
    virtual void sub_Slot05() = 0;
    virtual void sub_Slot06() = 0;
    virtual void sub_Slot07() = 0;
    virtual void sub_Slot08() = 0;
    virtual void sub_Slot09() = 0;
    virtual LootFilterEntryRecord* GetRecord() = 0;    // vtable +0x50
};

class LootFilterRuleDetailsList;

// 0x000000014151E920
bool sub_000000014151E920_Less(LootFilterRuleDetailsList*, LootFilterRuleDetailsListEntry* pLeft, LootFilterRuleDetailsListEntry* pRight)
{
    LootFilterEntryRecord* pLeftRecord = pLeft->GetRecord();
    LootFilterEntryRecord* pRightRecord = pRight->GetRecord();
#line 517 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
    D2_ASSERT(pLeftRecord && pRightRecord);
    if (pLeftRecord->nSortGroup != pRightRecord->nSortGroup)
    {
        return pLeftRecord->nSortGroup < pRightRecord->nSortGroup;
    }
    return pLeftRecord->nSortIndex < pRightRecord->nSortIndex;
}
