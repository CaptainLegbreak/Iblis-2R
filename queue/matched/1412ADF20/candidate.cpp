// iblis: std:c++17
#include <atomic>
#include <new>
#include <cstring>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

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

struct IMemory_1412ADF20
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1412ADF20
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1412ADF20* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
typedef void* Entry_1412ADF20;

struct Vector_1412ADF20
{
    Entry_1412ADF20* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1412ADF20& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1412ADF20* const pMemory = (IMemory_1412ADF20*)sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1412ADF20*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1412ADF20**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1412ADF20* p, Entry_1412ADF20* pEnd, Entry_1412ADF20* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reallocate(unsigned long long nNew)
    {
        nCapacity = nNew;
        Entry_1412ADF20* const pNew = static_cast<Entry_1412ADF20*>(Allocate(nNew * sizeof(Entry_1412ADF20), 16));
        MoveRange(pData, pData + nSize, pNew);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop that settles the operand order of the growth below
            const unsigned long long nHalf = nCapacity >> 1;
            unsigned long long nNew;
            if (nHalf + nCapacity < nWanted)
                nNew = nWanted;
            else
                nNew = nHalf + nCapacity;
            Reallocate(nNew);
        }
    }
    __forceinline void PushBack(const Entry_1412ADF20& tValue);
};

__forceinline void Vector_1412ADF20::PushBack(const Entry_1412ADF20& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1412ADF20* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

class __declspec(novtable) Counts_1412ADF20
{
public:
    Counts_1412ADF20() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared reference: the object and its control block.
static __forceinline Counts_1412ADF20* Take(Counts_1412ADF20*& a, Counts_1412ADF20* b) { Counts_1412ADF20* const p = a; a = b; return p; }
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    Counts_1412ADF20* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, Counts_1412ADF20* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        Counts_1412ADF20* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        pObject = o.pObject;
        o.pObject = nullptr;
        Counts_1412ADF20* const pOld = Take(pRefCount, o.pRefCount);
        o.pRefCount = nullptr;
        if (pOld)
            pOld->Release();
        return *this;
    }
};


// The entries of a group, in order and by name.
struct List_1412ADF20
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_1412ADF20() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Names_1412ADF20
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Names_1412ADF20() : nBuckets(8), nSize(0), fMaxLoad(1.0f) { ppBuckets = nullptr; }
};
struct Info_1412ADF20;
struct Group_1412ADF20
{
    List_1412ADF20 tInOrder;                          // 0x00
    Names_1412ADF20 tByName;                          // 0x18

    __forceinline Group_1412ADF20() {}
    void Set(Text_141311330 tName, const Info_1412ADF20* pInfo);   // 0x00000001412ADB40
};
struct Table_1412AD450;
void sub_00000001412AD450(Table_1412AD450* pThis);   // 0x00000001412AD450
// A name and the entries under it.
extern const char g_000000014170B510[];   // 0x000000014170B510
struct Texts_1412ADF20
{
    Text_141311330 tFirst;                  // 0x00
    Group_1412ADF20 tEntries;                         // 0x28
};
struct Item_1412ADF20
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable store
    union { Texts_1412ADF20 tTexts; };                // 0x08

    __forceinline Item_1412ADF20()
    {
        Texts_1412ADF20* p = (Texts_1412ADF20*)memset(&tTexts, 0, sizeof(tTexts));
        pVtbl = g_000000014170B510;
        for (int i = 0; i < 1; ++i)
            new (p + i) Texts_1412ADF20;
    }
    __forceinline ~Item_1412ADF20() {}
};
struct CountedItem_1412ADF20 : Counts_1412ADF20
{
    union { Item_1412ADF20 tObject; };                // 0x10

    __forceinline CountedItem_1412ADF20() : tObject() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400786B0
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};
__forceinline SharedRef<Item_1412ADF20> MakeItem()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(CountedItem_1412ADF20), 0x10);
    CountedItem_1412ADF20* pCounted;
    if (!pMemory)
        pCounted = nullptr;
    else
        pCounted = new (pMemory) CountedItem_1412ADF20();
    return SharedRef<Item_1412ADF20>(&pCounted->tObject, pCounted);
}
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Set_1412AE570;
void sub_00000001412AE570(Set_1412AE570* pMap, unsigned long long nRequested);   // 0x00000001412AE570
struct Pair_1412ADF20
{
    Text_141311330 tKey;                    // 0x00
    SharedRef<Item_1412ADF20> tValue;                 // 0x28

    __forceinline Pair_1412ADF20(const Text_141311330& t) : tKey(t), tValue() {}
};
struct Node_1412ADF20
{
    Node_1412ADF20* pNext;                            // 0x00
    Pair_1412ADF20 tPair;                             // 0x08
};
__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        const int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
__forceinline Node_1412ADF20** FindLink(Node_1412ADF20** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1412ADF20* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}
struct ItemMap_1412ADF20
{
    unsigned long long nBuckets;            // 0x00
    Node_1412ADF20** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Node_1412ADF20* Insert(Node_1412ADF20** ppBucket, const Text_141311330& tKey)
    {
        Node_1412ADF20* const pNode = (Node_1412ADF20*)Vector_1412ADF20::Allocate(sizeof(Node_1412ADF20), 16);
        pNode->pNext = *ppBucket;
        ::new (&pNode->tPair) Pair_1412ADF20(tKey);
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoad)
            sub_00000001412AE570((Set_1412AE570*)this, nBuckets * 2);
        return pNode;
    }
    __forceinline SharedRef<Item_1412ADF20>& operator[](const Text_141311330& tKey)
    {
        if (!ppBuckets)
            sub_00000001412AE570((Set_1412AE570*)this, nBuckets);
        Node_1412ADF20** const pBuckets = ppBuckets;
        struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
        Node_1412ADF20** ppBucket = &pBuckets[sub_000000014005F960(tText.pData, tText.nSize) & (nBuckets - 1)];
        Node_1412ADF20* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
        if (!pFound)
            return Insert(ppBucket, tKey)->tPair.tValue;
        return pFound->tPair.tValue;
    }
};
// A text that is made and dropped again without a trace: the buffer in it is what counts.
struct Scratch
{
    char* pData;
    long long nCapacity;
    char aRoom[16];
    __forceinline Scratch() : pData(aRoom), nCapacity(-1) {}
    __forceinline ~Scratch() { if (nCapacity >= 0) sub_0000000140B3AC60()->Free(pData); }
};
struct Info_1412ADF20;
// Walks the entries of a list of pointers.
struct EntryIterator
{
    void* const* it_;                       // 0x00

    __forceinline EntryIterator() : it_(nullptr) {}
    __forceinline explicit EntryIterator(void* const* p) : it_(p) {}
    __forceinline const Info_1412ADF20& operator*() const { return *reinterpret_cast<const Info_1412ADF20*>(*it_); }
    __forceinline EntryIterator& operator++() { ++it_; return *this; }
    __forceinline bool operator==(const EntryIterator& t) const { return it_ == t.it_; }
    __forceinline bool operator!=(const EntryIterator& t) const { return it_ != t.it_; }
};
// What the server says about an entry.
struct Info_1412ADF20
{
    char a00[0x38];
    const Text_141311330* pFirst;           // 0x38
    const Info_1412ADF20* const* ppEntries;           // 0x40
    int nEntries;                           // 0x48

    __forceinline EntryIterator begin() const { return EntryIterator((void* const*)ppEntries); }
    __forceinline EntryIterator end() const { return EntryIterator((void* const*)ppEntries + nEntries); }
};
struct Items_1412ADF20
{
    Vector_1412ADF20 tInOrder;              // 0x00
    ItemMap_1412ADF20 tByName;                        // 0x18

    void Set(Text_141311330 tName, const Info_1412ADF20* pInfo);
};

// Takes over an entry's texts; an entry that isn't there yet is made and listed.
// 0x00000001412ADF20
void Items_1412ADF20::Set(Text_141311330 tName, const Info_1412ADF20* pInfo)
{
    { Scratch tScratch; }
    SharedRef<Item_1412ADF20>& tItem = tByName[tName];
    if (!tItem.pObject)
    {
        tItem = MakeItem();
        Item_1412ADF20* const pNew = tItem.pObject;
        tInOrder.PushBack(pNew);
    }
    Item_1412ADF20* const pItem = tItem.pObject;
    ((String_1400357E0*)&pItem->tTexts.tFirst)->assign(pInfo->pFirst->pData, pInfo->pFirst->nSize);
    Group_1412ADF20& tEntries = pItem->tTexts.tEntries;
    sub_00000001412AD450((Table_1412AD450*)&tEntries);
    const Info_1412ADF20& tInfo = *pInfo;
    for (const Info_1412ADF20& tEntry : tInfo)
        tEntries.Set(*tEntry.pFirst, &tEntry);
}
