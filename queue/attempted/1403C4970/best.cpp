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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <class T>
struct Array_1403C4970
{
    using value_type = T;

    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_1403C4970() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    explicit Array_1403C4970(int) {}
    __forceinline ~Array_1403C4970()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    void push_back(const T& tValue);
    T* begin() const { return pData; }
    T* end() const { return pData + nSize; }
};

// An item offered for trade; the slot is -1 while it lies on the table.
struct TradeItem_1403C4970
{
    int nItemId;                            // 0x00
    int nQuality;                           // 0x04
    int nFlags;                             // 0x08
    int unk0x0C;                            // 0x0C
    int nSlot;                              // 0x10
};
// An item the other side has agreed to.
struct AgreedItem_1403C4970
{
    int nItemId;                            // 0x00
    int nQuality;                           // 0x04
    int nFlags;                             // 0x08
    int unk0x0C;                            // 0x0C
};
typedef Array_1403C4970<TradeItem_1403C4970> TradeItems_1403C4970;
typedef Array_1403C4970<AgreedItem_1403C4970> AgreedItems_1403C4970;

struct AllocatorVtbl
{
    void* pfnSlot0;
    void* (*pfnAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

// Copies the agreed items, in storage from the arena allocator. Defined here because the link knew what it leaves alone.
// 0x00000001403C66D0
static __declspec(noinline) AgreedItems_1403C4970* sub_00000001403C66D0(AgreedItems_1403C4970* pThis, const AgreedItems_1403C4970* pFrom)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    pThis->bNotOwned = 0;
    const AgreedItem_1403C4970* pEnd = pFrom->pData + pFrom->nSize;
    const AgreedItem_1403C4970* pSource = pFrom->pData;
    const long long nCount = pEnd - pSource;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfnAlloc = (*reinterpret_cast<AllocatorVtbl**>(pAllocator))->pfnAlloc;
    AgreedItem_1403C4970* pDest = static_cast<AgreedItem_1403C4970*>(pfnAlloc(pAllocator, nCount * sizeof(AgreedItem_1403C4970), 0x10));
    pThis->pData = pDest;
    pThis->nCapacity = nCount;
    pThis->bNotOwned = 0;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    pThis->nSize = nCount;
    return pThis;
}

struct IsFree_1403C4970
{
    IsFree_1403C4970() {}
};
struct Less_1403C4970
{
};
typedef std::back_insert_iterator<TradeItems_1403C4970> TradeItemInserter;
TradeItemInserter* sub_00000001403C69D0(TradeItemInserter* pResult, const TradeItem_1403C4970* pFirst, const TradeItem_1403C4970* pLast, TradeItemInserter tOut, IsFree_1403C4970 tIsFree);   // 0x00000001403C69D0
// iblis: differs the same object under the type this unit uses
void sub_00000001403C70E0(TradeItem_1403C4970* pFirst, TradeItem_1403C4970* pLast, long long nIdeal, Less_1403C4970 tLess);   // 0x00000001403C70E0
// iblis: differs the same object under the type this unit uses
void sub_00000001403C6EB0(AgreedItem_1403C4970* pFirst, AgreedItem_1403C4970* pLast, long long nIdeal, Less_1403C4970 tLess);   // 0x00000001403C6EB0
// iblis: differs the same object under the type this unit uses

inline void SortRange(TradeItem_1403C4970* pFirst, TradeItem_1403C4970* pLast)
{
    sub_00000001403C70E0(pFirst, pLast, pLast - pFirst, Less_1403C4970{});
}
inline void SortRange(AgreedItem_1403C4970* pFirst, AgreedItem_1403C4970* pLast)
{
    sub_00000001403C6EB0(pFirst, pLast, pLast - pFirst, Less_1403C4970{});
}

template <class T>
inline void Sort(T& tItems)
{
    SortRange(tItems.begin(), tItems.end());
}

inline bool IsSameItem(const TradeItem_1403C4970& tItem, const AgreedItem_1403C4970& tAgreed)
{
    return tItem.nItemId == tAgreed.nItemId && tItem.nQuality == tAgreed.nQuality && ((tItem.nFlags ^ tAgreed.nFlags) & 0x15004B10) == 0;
}

inline bool AreSameItems(const TradeItems_1403C4970& tItems, const AgreedItems_1403C4970& tAgreed)
{
    return std::mismatch(tItems.begin(), tItems.end(), tAgreed.begin(), IsSameItem) == std::make_pair(tItems.end(), tAgreed.end());
}

struct D2TradeStrc_1403C2BB0
{
    int nTradeId;                           // 0x00
    int unk0x04;                            // 0x04
    int nUnitGUID;                          // 0x08
    int unk0x0C;                            // 0x0C
    unsigned long long unk0x10;             // 0x10
    AgreedItems_1403C4970 tAgreed;          // 0x18
    char unk0x30[0x18];
    TradeItems_1403C4970 tOffered;          // 0x48
};

// Whether both sides of a trade still offer exactly the items the other side agreed to.
// 0x00000001403C4970
bool sub_00000001403C4970(const D2TradeStrc_1403C2BB0* pTrade, const D2TradeStrc_1403C2BB0* pPartner)
{
    const IsFree_1403C4970 tIsFree;
    TradeItems_1403C4970 tOwn;
    void* pEnd;
    sub_00000001403C69D0(reinterpret_cast<TradeItemInserter*>(&pEnd), pTrade->tOffered.begin(), pTrade->tOffered.end(), std::back_inserter(tOwn), tIsFree);
    TradeItems_1403C4970 tOther;
    sub_00000001403C69D0(reinterpret_cast<TradeItemInserter*>(&pEnd), pPartner->tOffered.begin(), pPartner->tOffered.end(), std::back_inserter(tOther), tIsFree);
    if (tOwn.nSize != pPartner->tAgreed.nSize || tOther.nSize != pTrade->tAgreed.nSize)
        return false;
    AgreedItems_1403C4970 tOwnAgreed(0);
    sub_00000001403C66D0(&tOwnAgreed, &pPartner->tAgreed);
    AgreedItems_1403C4970 tOtherAgreed(0);
    sub_00000001403C66D0(&tOtherAgreed, &pTrade->tAgreed);
    Sort(tOwn);
    Sort(tOther);
    Sort(tOtherAgreed);
    Sort(tOwnAgreed);
    return AreSameItems(tOwn, tOwnAgreed) && AreSameItems(tOther, tOtherAgreed);
}
