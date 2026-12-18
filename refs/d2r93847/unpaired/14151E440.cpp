// iblis: std:c++17
// 0x000000014151E440  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter UI). When the entry's category (+0x10) asks for it (+0x0A), hands every child entry of the
// map at +0x48 (red-black tree, the entry at +0x28 of each node) whose own category asks for it too a fresh
// blz::function (func_poly.h; a capture-free lambda, wrapper vtable 0x141FE1450) through virtual +0x78.

typedef unsigned long long size_t;

inline void* operator new(size_t, void* pMemory) noexcept
{
    return pMemory;
}

struct LootFilterCategory
{
    unsigned char pad0000[0x0A];
    bool bCheckVisible;                                // +0x0A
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

void* sub_000000014151DF80(LootFilterRuleCallable* pCallable, size_t nSize, size_t nAlign, bool bAllowInline);   // 0x000000014151DF80
extern const void* const g_0000000141FE1450[];   // 0x0000000141FE1450

// non-original: the capture-free lambda's implementation (vtable 0x141FE1450) is written as its vtable pointer, so
// that its virtual functions (separate functions of this file) need not be rebuilt here
struct LootFilterVisitImpl
{
    const void* const* pVTable;                        // +0x00
};

template <typename F>
inline LootFilterRuleCallable::LootFilterRuleCallable(const F& fn)
{
    nTaggedObject = 1;
    LootFilterVisitImpl* pImpl = static_cast<LootFilterVisitImpl*>(sub_000000014151DF80(this, sizeof(LootFilterVisitImpl), 8, true));
    pImpl->pVTable = g_0000000141FE1450;
}

struct LootFilterVisitLambda
{
};

class LootFilterRuleDetailsListEntry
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
};

struct LootFilterEntryNode
{
    LootFilterEntryNode* pParent;                      // +0x00
    LootFilterEntryNode* pLeft;                        // +0x08
    LootFilterEntryNode* pRight;                       // +0x10
    char _unk0x18[0x10];
    LootFilterRuleDetailsListEntry tEntry;             // +0x28
};

struct LootFilterEntryIterator
{
    LootFilterEntryNode* pNode;

    LootFilterRuleDetailsListEntry& operator*() const
    {
        return pNode->tEntry;
    }

    bool operator!=(const LootFilterEntryIterator& other) const
    {
        return pNode != other.pNode;
    }

    LootFilterEntryIterator& operator++()
    {
        LootFilterEntryNode* pCurrent = pNode;
        if (pCurrent->pRight)
        {
            pCurrent = pCurrent->pRight;
            while (pCurrent->pLeft)
            {
                pCurrent = pCurrent->pLeft;
            }
        }
        else
        {
            LootFilterEntryNode* pParent = pCurrent->pParent;
            while (pCurrent == pParent->pRight)
            {
                pCurrent = pParent;
                pParent = pParent->pParent;
            }
            if (pCurrent->pRight != pParent)
            {
                pCurrent = pParent;
            }
        }
        pNode = pCurrent;
        return *this;
    }
};

struct LootFilterEntryMap
{
    LootFilterEntryNode tHeader;                       // pParent = root, pLeft = leftmost

    LootFilterEntryIterator begin()
    {
        return { tHeader.pLeft };
    }

    LootFilterEntryIterator end()
    {
        return { &tHeader };
    }
};

struct LootFilterSortMode
{
    unsigned char nMode;                               // +0x00
    unsigned char pad0001[0x0A - 0x01];
    bool bCheckVisible;                                // +0x0A
};

struct LootFilterRuleDetailsList
{
    char _unk0x00[0x10];
    const LootFilterSortMode* pSortMode;               // +0x10
    char _unk0x18[0x48 - 0x18];
    LootFilterEntryMap tEntries;                       // +0x48
};

// 0x000000014151E440
void sub_000000014151E440(LootFilterRuleDetailsList* pList)
{
    if (pList->pSortMode && pList->pSortMode->bCheckVisible)
    {
        for (LootFilterRuleDetailsListEntry& tEntry : pList->tEntries)
        {
            if (tEntry.pCategory ? tEntry.pCategory->bCheckVisible : 0)
            {
                tEntry.ForEachChild(LootFilterRuleCallable(LootFilterVisitLambda()));
            }
        }
    }
}
