#include <algorithm>
#include <iterator>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

template <class T>
struct Array_14041CF60
{
    using value_type = T;

    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_14041CF60() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    explicit Array_14041CF60(int) {}
    __forceinline ~Array_14041CF60()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
    void push_back(const T& tValue);
    T* begin() const { return pData; }
    T* end() const { return pData + nSize; }
};

// An item offered for trade; the slot is -1 while it lies on the table.
struct TradeItem_14041CF60
{
    int nItemId;                            // 0x00
    int nQuality;                           // 0x04
    int nFlags;                             // 0x08
    int unk0x0C;                            // 0x0C
    int nSlot;                              // 0x10
};
// An item the other side has agreed to.
struct AgreedItem_14041CF60
{
    int nItemId;                            // 0x00
    int nQuality;                           // 0x04
    int nFlags;                             // 0x08
    int unk0x0C;                            // 0x0C
};
typedef Array_14041CF60<TradeItem_14041CF60> TradeItems_14041CF60;
typedef Array_14041CF60<AgreedItem_14041CF60> AgreedItems_14041CF60;

struct AllocatorVtbl
{
    void* pfnSlot0;
    void* (*pfnAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

// Copies the agreed items, in storage from the arena allocator. Defined here because the link knew what it leaves alone.
// 0x000000014041ECA0
static __declspec(noinline) AgreedItems_14041CF60* sub_000000014041ECA0(AgreedItems_14041CF60* pThis, const AgreedItems_14041CF60* pFrom)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    pThis->bNotOwned = 0;
    const AgreedItem_14041CF60* pEnd = pFrom->pData + pFrom->nSize;
    const AgreedItem_14041CF60* pSource = pFrom->pData;
    const long long nCount = pEnd - pSource;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    auto pfnAlloc = (*reinterpret_cast<AllocatorVtbl**>(pAllocator))->pfnAlloc;
    AgreedItem_14041CF60* pDest = static_cast<AgreedItem_14041CF60*>(pfnAlloc(pAllocator, nCount * sizeof(AgreedItem_14041CF60), 0x10));
    pThis->pData = pDest;
    pThis->nCapacity = nCount;
    pThis->bNotOwned = 0;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    pThis->nSize = nCount;
    return pThis;
}

struct IsFree_14041CF60
{
    IsFree_14041CF60() {}
};
struct Less_14041CF60
{
};
typedef std::back_insert_iterator<TradeItems_14041CF60> TradeItemInserter;
TradeItemInserter* sub_000000014041EFA0(TradeItemInserter* pResult, const TradeItem_14041CF60* pFirst, const TradeItem_14041CF60* pLast, TradeItemInserter tOut, IsFree_14041CF60 tIsFree);   // 0x000000014041EFA0
// iblis: differs the same object under the type this unit uses
void sub_000000014041F6B0(TradeItem_14041CF60* pFirst, TradeItem_14041CF60* pLast, long long nIdeal, Less_14041CF60 tLess);   // 0x000000014041F6B0
// iblis: differs the same object under the type this unit uses
void sub_000000014041F480(AgreedItem_14041CF60* pFirst, AgreedItem_14041CF60* pLast, long long nIdeal, Less_14041CF60 tLess);   // 0x000000014041F480
// iblis: differs the same object under the type this unit uses

inline void SortRange(TradeItem_14041CF60* pFirst, TradeItem_14041CF60* pLast)
{
    sub_000000014041F6B0(pFirst, pLast, pLast - pFirst, Less_14041CF60{});
}
inline void SortRange(AgreedItem_14041CF60* pFirst, AgreedItem_14041CF60* pLast)
{
    sub_000000014041F480(pFirst, pLast, pLast - pFirst, Less_14041CF60{});
}

template <class T>
inline void Sort(T& tItems)
{
    SortRange(tItems.begin(), tItems.end());
}

inline bool IsSameItem(const TradeItem_14041CF60& tItem, const AgreedItem_14041CF60& tAgreed)
{
    return tItem.nItemId == tAgreed.nItemId && tItem.nQuality == tAgreed.nQuality && ((tItem.nFlags ^ tAgreed.nFlags) & 0x15004B10) == 0;
}

inline bool AreSameItems(const TradeItems_14041CF60& tItems, const AgreedItems_14041CF60& tAgreed)
{
    return std::mismatch(tItems.begin(), tItems.end(), tAgreed.begin(), IsSameItem) == std::make_pair(tItems.end(), tAgreed.end());
}

struct D2TradeStrc_14041B1A0
{
    int nTradeId;                           // 0x00
    int unk0x04;                            // 0x04
    int nUnitGUID;                          // 0x08
    int unk0x0C;                            // 0x0C
    unsigned long long unk0x10;             // 0x10
    AgreedItems_14041CF60 tAgreed;          // 0x18
    char unk0x30[0x18];
    TradeItems_14041CF60 tOffered;          // 0x48
};

// Whether both sides of a trade still offer exactly the items the other side agreed to.
// 0x000000014041CF60
bool sub_000000014041CF60(const D2TradeStrc_14041B1A0* pTrade, const D2TradeStrc_14041B1A0* pPartner)
{
    const IsFree_14041CF60 tIsFree;
    TradeItems_14041CF60 tOwn;
    void* pEnd;
    sub_000000014041EFA0(reinterpret_cast<TradeItemInserter*>(&pEnd), pTrade->tOffered.begin(), pTrade->tOffered.end(), std::back_inserter(tOwn), tIsFree);
    TradeItems_14041CF60 tOther;
    sub_000000014041EFA0(reinterpret_cast<TradeItemInserter*>(&pEnd), pPartner->tOffered.begin(), pPartner->tOffered.end(), std::back_inserter(tOther), tIsFree);
    if (tOwn.nSize != pPartner->tAgreed.nSize || tOther.nSize != pTrade->tAgreed.nSize)
        return false;
    AgreedItems_14041CF60 tOwnAgreed(0);
    sub_000000014041ECA0(&tOwnAgreed, &pPartner->tAgreed);
    AgreedItems_14041CF60 tOtherAgreed(0);
    sub_000000014041ECA0(&tOtherAgreed, &pTrade->tAgreed);
    Sort(tOwn);
    Sort(tOther);
    Sort(tOtherAgreed);
    Sort(tOwnAgreed);
    return AreSameItems(tOwn, tOwnAgreed) && AreSameItems(tOther, tOtherAgreed);
}
