// Collects the index spans and the queued updates of a key, and builds the key's state from them.
#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
enum ECascHeap { kCascHeap };
__forceinline void* operator new[](unsigned long long nSize, ECascHeap)
{
    IAllocator* pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Allocate(nSize, 16);
}
__forceinline void Delete_140AF5D00(void* p)
{
    IAllocator* pAllocator = GetAllocator();
    if (p)
        pAllocator->Free(p);
}

#pragma pack(push, 1)
struct Span_140AFA050
{
    unsigned char aKey[9];                  // 0x00
    unsigned char aOffset[5];               // 0x09
    unsigned char aSize[4];                 // 0x0E
};
struct Update_140AFA050
{
    unsigned char aKey[9];                  // 0x00
    unsigned char aOffset[5];               // 0x09
    unsigned int nSize;                     // 0x0E
    unsigned char nType;                    // 0x12
};
#pragma pack(pop)

struct KeyState_140AFA050
{
    void sub_0000000140AFA050(const Span_140AFA050* pSpans, const Span_140AFA050* pSpansEnd, const Update_140AFA050* const* ppQueued, const Update_140AFA050* const* ppQueuedEnd,
        const Update_140AFA050* pUpdates, const Update_140AFA050* pUpdatesEnd);   // 0x0000000140AFA050
};

struct Slot_140AF5D00
{
    unsigned int nCheck;                    // 0x00, 0 when the slot is free
    Update_140AFA050 tUpdate;               // 0x04
    unsigned char nPad;                     // 0x17
};
struct Page_140AF5D00
{
    Slot_140AF5D00 aSlots[21];              // 0x000
    char aPad[8];                           // 0x1F8
};

// A list with room for N elements of its own.
template <class T, unsigned int N> struct SmallVector_140AF5D00
{
    T* pBegin;                              // 0x00
    T* pEnd;                                // 0x08
    T* pCapacity;                           // 0x10
    T aInline[N];                           // 0x18

    SmallVector_140AF5D00() : pBegin(aInline), pEnd(aInline), pCapacity(aInline + N) {}
    ~SmallVector_140AF5D00()
    {
        if (pBegin != aInline)
            Delete_140AF5D00(pBegin);
    }
    void Grow()
    {
        const unsigned long long nCapacity = (pCapacity - pBegin) * 2;
        const unsigned long long nSize = pEnd - pBegin;
        T* pNew = new (kCascHeap) T[nCapacity];
        memcpy(pNew, pBegin, nSize * sizeof(T));
        pEnd = pNew + nSize;
        pCapacity = pNew + nCapacity;
        if (pBegin != aInline)
            Delete_140AF5D00(pBegin);
        pBegin = pNew;
    }
    void Add(const T& tValue)
    {
        if (pEnd == pCapacity)
            Grow();
        *pEnd = tValue;
        ++pEnd;
    }
};

struct Key_140AF42E0
{
    unsigned char aKey[9];                  // 0x00
};
struct Index_140AF42E0
{
    char pad_0000[0x58];
    const Span_140AFA050* pSpans;           // 0x58
    unsigned int nSpans;                    // 0x60
    const Page_140AF5D00* pPages;           // 0x68
    unsigned int nPages;                    // 0x70

    void sub_0000000140AF5D00(const Key_140AF42E0* pKey, KeyState_140AFA050* pState, unsigned int* pPage, unsigned int* pSlot);
};

// 0x0000000140AF5D00
void Index_140AF42E0::sub_0000000140AF5D00(const Key_140AF42E0* pKey, KeyState_140AFA050* pState, unsigned int* pPage, unsigned int* pSlot)
{
    const Span_140AFA050* pTable = pSpans;
    const unsigned int nCount = nSpans;
    unsigned int nFirst = 0;
    unsigned int nLast = nCount;
    while (nFirst != nLast)
    {
        const unsigned int nMiddle = (nFirst + nLast) / 2;
        const int nOrder = memcmp(pKey->aKey, pTable[nMiddle].aKey, 9);
        if (nOrder == 0)
        {
            nFirst = nMiddle;
            break;
        }
        if (nOrder < 0)
            nLast = nMiddle;
        else
            nFirst = nMiddle + 1;
    }
    if (nFirst != nLast)
    {
        nLast = nFirst + 1;
        while (nFirst > 0 && memcmp(pTable[nFirst - 1].aKey, pKey->aKey, 9) == 0)
            --nFirst;
        while (nLast < nCount && memcmp(pTable[nLast].aKey, pKey->aKey, 9) == 0)
            ++nLast;
    }

    const Page_140AF5D00* pAllPages = pPages;
    SmallVector_140AF5D00<const Update_140AFA050*, 32> tQueued;
    unsigned int iPage = 0;
    unsigned int iSlot = 0;
    for (; iPage < nPages; ++iPage)
    {
        for (iSlot = 0; iSlot < 21; ++iSlot)
        {
            const Slot_140AF5D00* pEntry = &pAllPages[iPage].aSlots[iSlot];
            if (pEntry->nCheck == 0)
                goto done;
            const Update_140AFA050* pUpdate = &pEntry->tUpdate;
            if (pUpdate->aKey[0] == pKey->aKey[0] && memcmp(pUpdate->aKey, pKey->aKey, 9) == 0)
                tQueued.Add(pUpdate);
        }
    }
done:
    pState->sub_0000000140AFA050(pTable + nFirst, pTable + nLast, tQueued.pBegin, tQueued.pEnd, nullptr, nullptr);
    if (pPage)
        *pPage = iPage;
    if (pSlot)
        *pSlot = iSlot;
}
