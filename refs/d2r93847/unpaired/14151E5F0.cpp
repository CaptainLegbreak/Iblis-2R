// 0x000000014151E5F0  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter UI). Sort order of two list entries by their records (virtual +0x50): in sort mode 0x1A,
// records of different +0x12E kinds put kind 0x26 last; otherwise by +0x50, then +0x84, then the entries' own
// key (virtual +0x68).
#include "D2Assert.h"

struct LootFilterRecord
{
    unsigned char pad0000[0x84];
    unsigned int nOrder;                               // +0x84
    unsigned char pad0088[0x12E - 0x88];
    unsigned short nKind;                              // +0x12E
};

class LootFilterListEntry
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual void Reserved40();
    virtual void Reserved48();
    virtual const LootFilterRecord* GetRecord();       // +0x50
    virtual void Reserved58();
    virtual void Reserved60();
    virtual int GetSortKey();                          // +0x68

    unsigned char pad0008[0x50 - 0x08];
    unsigned char nGroup;                              // +0x50
};

struct LootFilterSortMode
{
    unsigned char nMode;                               // +0x00
};

struct LootFilterRuleDetailsList
{
    unsigned char pad0000[0x10];
    const LootFilterSortMode* pSortMode;               // +0x10
};

// 0x000000014151E5F0
bool sub_000000014151E5F0_CompareEntries(const LootFilterRuleDetailsList* pList, LootFilterListEntry* pLeft, LootFilterListEntry* pRight)
{
    const LootFilterRecord* pLeftRecord = pLeft->GetRecord();
    const LootFilterRecord* pRightRecord = pRight->GetRecord();
#line 552 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
    D2_ASSERT(pLeftRecord && pRightRecord);

    if (pList->pSortMode && pList->pSortMode->nMode == 0x1A && pLeftRecord->nKind != pRightRecord->nKind
        && (pLeftRecord->nKind == 0x26 || pRightRecord->nKind == 0x26))
    {
        return pLeftRecord->nKind != 0x26;
    }

    if (pLeft->nGroup == pRight->nGroup)
    {
        if (pLeftRecord->nOrder == pRightRecord->nOrder)
        {
            return pLeft->GetSortKey() < pRight->GetSortKey();
        }

        return pLeftRecord->nOrder < pRightRecord->nOrder;
    }

    return pLeft->nGroup < pRight->nGroup;
}
