// iblis: std:c++17
// 0x000000014151EC00  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter UI). Points a category entry of the rule details list at a rule: unless forced, an entry
// under a checked parent is checked; otherwise it is checked when the category's key is in the rule's equipment
// (+0x58) or misc (+0xC0) category set. The entry then hands its children a callable that carries the rule
// (virtual +0x78), and an unchecked entry collapses (virtual +0x20). The category entry is named apart from the item
// entry (0x14151ED50, LootFilterRuleDetailsListEntry::SetRule) so the two SetRule bodies can link side by side.
#include "D2Assert.h"

typedef unsigned long long size_t;

inline void* operator new(size_t, void* pMemory) noexcept
{
    return pMemory;
}

struct LootFilterKeyNode
{
    LootFilterKeyNode* pNext;                          // +0x00
    unsigned char nKey;                                // +0x08
};

__forceinline unsigned long long LootFilterHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct LootFilterKeySet
{
    unsigned long long nBucketCount;                   // +0x00
    LootFilterKeyNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10

    struct ConstIterator
    {
        const LootFilterKeyNode* pNode;

        ConstIterator(const LootFilterKeyNode* pNewNode) : pNode(pNewNode)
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

    __forceinline LootFilterKeyNode* const* BucketFor(const unsigned char& nKey) const
    {
        unsigned long long nHash = LootFilterHash(nKey);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        return &ppBuckets[nHash & (nBucketCount - 1)];
    }

    ConstIterator Find(unsigned char nKey) const
    {
        if (!ppBuckets)
        {
            return End();
        }

        LootFilterKeyNode* const* ppLink = BucketFor(nKey);
        for (LootFilterKeyNode* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        {
            ppLink = &pNode->pNext;
        }

        return ConstIterator(*ppLink);
    }
};

struct LootFilterRule
{
    unsigned char pad0000[0x58];
    LootFilterKeySet tEquipmentCategories;             // +0x58
    unsigned char pad0070[0xC0 - 0x70];
    LootFilterKeySet tMiscCategories;                  // +0xC0
};

struct LootFilterCategory
{
    unsigned char nKey;                                // +0x00
    unsigned char pad0001[0x07];
    bool bEquipment;                                   // +0x08
};

// a blz type-erased callable: 0x28 bytes of inline storage, or a heap object tagged with bit 0
struct LootFilterRuleCallable
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    template <typename F>
    LootFilterRuleCallable(const F& fn);
    LootFilterRuleCallable(LootFilterRuleCallable&& other);
    ~LootFilterRuleCallable();
};

void* sub_000000014151DF80_Allocate(LootFilterRuleCallable* pCallable, size_t nSize, size_t nAlign, bool bAllowInline);   // 0x000000014151DF80
extern const void* const g_0000000141FE13F0[];   // 0x0000000141FE13F0

// non-original: the callable's implementation (vtable 0x141FE13F0) is written as the vtable pointer and the capture,
// so that its virtual functions (separate functions of this file) need not be rebuilt here
struct LootFilterRuleCapture
{
    const LootFilterRule* pRule;
};

struct LootFilterRuleCallableImpl
{
    const void* const* pVTable;                        // +0x00
    LootFilterRuleCapture tCapture;                    // +0x08
};

template <typename F>
inline LootFilterRuleCallable::LootFilterRuleCallable(const F& fn)
{
    nTaggedObject = 1;
    LootFilterRuleCallableImpl* pImpl = static_cast<LootFilterRuleCallableImpl*>(sub_000000014151DF80_Allocate(this, sizeof(LootFilterRuleCallableImpl), 8, true));
    new (&pImpl->tCapture) LootFilterRuleCapture(fn);
    pImpl->pVTable = g_0000000141FE13F0;
}


class LootFilterRuleDetailsCategoryEntry
{
public:
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void SetExpanded(bool bExpanded);                         // +0x20
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void ForEachChild(LootFilterRuleCallable fnVisit);       // +0x78

    unsigned char pad0008[0x10 - 0x08];
    const LootFilterCategory* pCategory;               // +0x10
    unsigned char pad0018[0x28 - 0x18];
    bool bChecked;                                     // +0x28
    unsigned char pad0029[0x30 - 0x29];
    const LootFilterRuleDetailsCategoryEntry* pParent;     // +0x30
    const LootFilterRule* pRule;                       // +0x38

    void SetRule(const LootFilterRule* pNewRule, bool bForce);
};

// 0x000000014151EC00
void LootFilterRuleDetailsCategoryEntry::SetRule(const LootFilterRule* pNewRule, bool bForce)
{
    pRule = pNewRule;
#line 134 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
    D2_ASSERT(pCategory);

    if (!bForce && pParent && pParent->bChecked == true)
    {
        bChecked = true;
    }
    else
    {
        const LootFilterKeySet& tSet = pCategory->bEquipment ? pRule->tEquipmentCategories : pRule->tMiscCategories;
        const unsigned char nKey = pCategory ? pCategory->nKey : 0;
        if (tSet.Find(nKey) != tSet.End())
        {
            bChecked = true;
        }
        else
        {
            bChecked = false;
        }
    }

    LootFilterRuleCapture tCapture = { pNewRule };
    ForEachChild(LootFilterRuleCallable(tCapture));

    if (bChecked != true)
    {
        SetExpanded(false);
    }
}
