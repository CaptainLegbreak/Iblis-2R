// 0x000000014151ED50  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter UI). Points a details-list entry at a rule and shows whether the entry's item code is in the
// rule's equipment (+0x78) or misc item (+0xE0) codes, as its checked state (virtual +0x10). Unless forced, an
// entry whose state +0x28 is 1 and that 0x14151E5B0 shows (when its category asks) is just checked.

#include "D2Assert.h"

struct LootFilterCodeNode
{
    LootFilterCodeNode* pNext;                         // +0x00
    unsigned int nCode;                                // +0x08
};

__forceinline unsigned long long LootFilterHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct LootFilterCodeSet
{
    unsigned long long nBucketCount;                   // +0x00
    LootFilterCodeNode** ppBuckets;                    // +0x08
    unsigned long long nSize;                          // +0x10

    __forceinline LootFilterCodeNode* const* BucketFor(const unsigned int& nCode) const
    {
        unsigned long long nHash = LootFilterHash(nCode);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        return &ppBuckets[nHash & (nBucketCount - 1)];
    }

    struct ConstIterator
    {
        const LootFilterCodeNode* pNode;

        ConstIterator(const LootFilterCodeNode* pNewNode) : pNode(pNewNode)
        {
        }

        bool operator!=(const ConstIterator& tOther) const
        {
            return pNode != tOther.pNode;
        }
    };

    ConstIterator End() const
    {
        return ConstIterator(nullptr);
    }

    ConstIterator Find(unsigned int nCode) const
    {
        if (!ppBuckets)
        {
            return End();
        }

        LootFilterCodeNode* const* ppLink = BucketFor(nCode);
        for (LootFilterCodeNode* pNode = *ppLink; pNode && nCode != pNode->nCode; pNode = pNode->pNext)
        {
            ppLink = &pNode->pNext;
        }

        return ConstIterator(*ppLink);
    }
};

struct LootFilterRule
{
    unsigned char pad0000[0x78];
    LootFilterCodeSet tEquipmentCodes;                 // +0x78
    unsigned char pad0090[0xE0 - 0x90];
    LootFilterCodeSet tMiscItemCodes;                  // +0xE0
};

struct LootFilterCategory
{
    unsigned char pad0000[0x08];
    bool bEquipment;                                   // +0x08
    unsigned char pad0009;
    bool bCheckVisible;                                // +0x0A
};

struct LootFilterItem
{
    unsigned char pad0000[0x80];
    unsigned int nCode;                                // +0x80
};

struct LootFilterEntryState
{
    unsigned char pad0000[0x28];
    unsigned char nState;                              // +0x28
};

class LootFilterRuleDetailsListEntry
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void SetChecked(bool bChecked, void* pArg1, void* pArg2);   // +0x10

    unsigned char nKind;                               // +0x08
    unsigned char pad0009[0x10 - 0x09];
    const LootFilterCategory* pCategory;               // +0x10
    unsigned char pad0018[0x30 - 0x18];
    const LootFilterEntryState* pState;                // +0x30
    const LootFilterRule* pRule;                       // +0x38
    const LootFilterItem* pItem;                       // +0x40

    bool IsShown();                                    // 0x000000014151E5B0
    void SetRule(const LootFilterRule* pNewRule, bool bForce);
};

// 0x000000014151ED50
void LootFilterRuleDetailsListEntry::SetRule(const LootFilterRule* pNewRule, bool bForce)
{
    pRule = pNewRule;
    if (nKind == 3 || !pItem || !pCategory)
    {
        return;
    }

    const bool bShown = pCategory->bCheckVisible ? IsShown() : true;
    if (!bForce && pState->nState == 1 && bShown)
    {
        SetChecked(true, nullptr, nullptr);
        return;
    }

    const LootFilterCodeSet& tCodes = pCategory->bEquipment ? pRule->tEquipmentCodes : pRule->tMiscItemCodes;
    if (tCodes.Find(pItem->nCode) != tCodes.End())
    {
        SetChecked(true, nullptr, nullptr);
    }
    else
    {
        SetChecked(false, nullptr, nullptr);
    }
}
