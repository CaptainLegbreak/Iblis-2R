// iblis: std:c++17
#include <atomic>
#include <new>
#include <cstring>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IMemory_1413349A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1413349A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1413349A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
typedef void* Entry_1413349A0;

struct Vector_1413349A0
{
    Entry_1413349A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1413349A0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1413349A0* const pMemory = (IMemory_1413349A0*)sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1413349A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1413349A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1413349A0* p, Entry_1413349A0* pEnd, Entry_1413349A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reallocate(unsigned long long nNew)
    {
        nCapacity = nNew;
        Entry_1413349A0* const pNew = static_cast<Entry_1413349A0*>(Allocate(nNew * sizeof(Entry_1413349A0), 16));
        MoveRange(pData, pData + nSize, pNew);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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
    __forceinline void PushBack(const Entry_1413349A0& tValue);
};

__forceinline void Vector_1413349A0::PushBack(const Entry_1413349A0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1413349A0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

class __declspec(novtable) Counts_1413349A0
{
public:
    Counts_1413349A0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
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
static __forceinline Counts_1413349A0* Take(Counts_1413349A0*& a, Counts_1413349A0* b) { Counts_1413349A0* const p = a; a = b; return p; }
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    Counts_1413349A0* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, Counts_1413349A0* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        Counts_1413349A0* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        pObject = o.pObject;
        o.pObject = nullptr;
        Counts_1413349A0* const pOld = Take(pRefCount, o.pRefCount);
        o.pRefCount = nullptr;
        if (pOld)
            pOld->Release();
        return *this;
    }
};


// The entries of a group, in order and by name.
struct List_1413349A0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_1413349A0() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Names_1413349A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Names_1413349A0() : nBuckets(8), nSize(0), fMaxLoad(1.0f) { ppBuckets = nullptr; }
};
struct Info_1413349A0;
struct Group_1413349A0
{
    List_1413349A0 tInOrder;                          // 0x00
    Names_1413349A0 tByName;                          // 0x18

    __forceinline Group_1413349A0() {}
    void Set(Text_1413A0190 tName, const Info_1413349A0* pInfo);   // 0x00000001413345C0
};
struct Table_141333F20;
void sub_0000000141333F20(Table_141333F20* pThis);   // 0x0000000141333F20
// A name and the entries under it.
extern const char g_00000001417F8B60[];   // 0x00000001417F8B60
struct Texts_1413349A0
{
    Text_1413A0190 tFirst;                  // 0x00
    Group_1413349A0 tEntries;                         // 0x28
};
struct Item_1413349A0
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable store
    union { Texts_1413349A0 tTexts; };                // 0x08

    __forceinline Item_1413349A0()
    {
        Texts_1413349A0* p = (Texts_1413349A0*)memset(&tTexts, 0, sizeof(tTexts));
        pVtbl = g_00000001417F8B60;
        for (int i = 0; i < 1; ++i)
            new (p + i) Texts_1413349A0;
    }
    __forceinline ~Item_1413349A0() {}
};
struct CountedItem_1413349A0 : Counts_1413349A0
{
    union { Item_1413349A0 tObject; };                // 0x10

    __forceinline CountedItem_1413349A0() : tObject() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400874E0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
};
__forceinline SharedRef<Item_1413349A0> MakeItem()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(CountedItem_1413349A0), 0x10);
    CountedItem_1413349A0* pCounted;
    if (!pMemory)
        pCounted = nullptr;
    else
        pCounted = new (pMemory) CountedItem_1413349A0();
    return SharedRef<Item_1413349A0>(&pCounted->tObject, pCounted);
}
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860
struct Set_141334FF0;
void sub_0000000141334FF0(Set_141334FF0* pMap, unsigned long long nRequested);   // 0x0000000141334FF0
struct Pair_1413349A0
{
    Text_1413A0190 tKey;                    // 0x00
    SharedRef<Item_1413349A0> tValue;                 // 0x28

    __forceinline Pair_1413349A0(const Text_1413A0190& t) : tKey(t), tValue() {}
};
struct Node_1413349A0
{
    Node_1413349A0* pNext;                            // 0x00
    Pair_1413349A0 tPair;                             // 0x08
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
__forceinline Node_1413349A0** FindLink(Node_1413349A0** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1413349A0* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}
struct ItemMap_1413349A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413349A0** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Node_1413349A0* Insert(Node_1413349A0** ppBucket, const Text_1413A0190& tKey)
    {
        Node_1413349A0* const pNode = (Node_1413349A0*)Vector_1413349A0::Allocate(sizeof(Node_1413349A0), 16);
        pNode->pNext = *ppBucket;
        ::new (&pNode->tPair) Pair_1413349A0(tKey);
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoad)
            sub_0000000141334FF0((Set_141334FF0*)this, nBuckets * 2);
        return pNode;
    }
    __forceinline SharedRef<Item_1413349A0>& operator[](const Text_1413A0190& tKey)
    {
        if (!ppBuckets)
            sub_0000000141334FF0((Set_141334FF0*)this, nBuckets);
        Node_1413349A0** const pBuckets = ppBuckets;
        struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
        Node_1413349A0** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBuckets - 1)];
        Node_1413349A0* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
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
    __forceinline ~Scratch() { if (nCapacity >= 0) sub_0000000140BB4BD0()->Free(pData); }
};
struct Info_1413349A0;
// Walks the entries of a list of pointers.
struct EntryIterator
{
    void* const* it_;                       // 0x00

    __forceinline EntryIterator() : it_(nullptr) {}
    __forceinline explicit EntryIterator(void* const* p) : it_(p) {}
    __forceinline const Info_1413349A0& operator*() const { return *reinterpret_cast<const Info_1413349A0*>(*it_); }
    __forceinline EntryIterator& operator++() { ++it_; return *this; }
    __forceinline bool operator==(const EntryIterator& t) const { return it_ == t.it_; }
    __forceinline bool operator!=(const EntryIterator& t) const { return it_ != t.it_; }
};
// What the server says about an entry.
struct Info_1413349A0
{
    char a00[0x38];
    const Text_1413A0190* pFirst;           // 0x38
    const Info_1413349A0* const* ppEntries;           // 0x40
    int nEntries;                           // 0x48

    __forceinline EntryIterator begin() const { return EntryIterator((void* const*)ppEntries); }
    __forceinline EntryIterator end() const { return EntryIterator((void* const*)ppEntries + nEntries); }
};
struct Items_1413349A0
{
    Vector_1413349A0 tInOrder;              // 0x00
    ItemMap_1413349A0 tByName;                        // 0x18

    void Set(Text_1413A0190 tName, const Info_1413349A0* pInfo);
};

// Takes over an entry's texts; an entry that isn't there yet is made and listed.
// 0x00000001413349A0
void Items_1413349A0::Set(Text_1413A0190 tName, const Info_1413349A0* pInfo)
{
    { Scratch tScratch; }
    SharedRef<Item_1413349A0>& tItem = tByName[tName];
    if (!tItem.pObject)
    {
        tItem = MakeItem();
        Item_1413349A0* const pNew = tItem.pObject;
        tInOrder.PushBack(pNew);
    }
    Item_1413349A0* const pItem = tItem.pObject;
    ((String_140035890*)&pItem->tTexts.tFirst)->assign(pInfo->pFirst->pData, pInfo->pFirst->nSize);
    Group_1413349A0& tEntries = pItem->tTexts.tEntries;
    sub_0000000141333F20((Table_141333F20*)&tEntries);
    const Info_1413349A0& tInfo = *pInfo;
    for (const Info_1413349A0& tEntry : tInfo)
        tEntries.Set(*tEntry.pFirst, &tEntry);
}
