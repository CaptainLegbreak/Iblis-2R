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

    __forceinline Text_141311330() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; *pData = 0; }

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

struct IMemory_1412E2B60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1412E2B60
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1412E2B60* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
typedef void* Entry_1412E2B60;

struct Vector_1412E2B60
{
    Entry_1412E2B60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1412E2B60& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1412E2B60* const pMemory = (IMemory_1412E2B60*)sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1412E2B60*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1412E2B60**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1412E2B60* p, Entry_1412E2B60* pEnd, Entry_1412E2B60* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reallocate(unsigned long long nNew)
    {
        nCapacity = nNew;
        Entry_1412E2B60* const pNew = static_cast<Entry_1412E2B60*>(Allocate(nNew * sizeof(Entry_1412E2B60), 16));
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
            // non-original: an empty loop (no code is left of it); it settles the operand order of the growth below
            for (int nOnce = 1; nOnce; --nOnce) {}
            const unsigned long long nHalf = nCapacity >> 1;
            unsigned long long nNew;
            if (nHalf + nCapacity < nWanted)
                nNew = nWanted;
            else
                nNew = nHalf + nCapacity;
            Reallocate(nNew);
        }
    }
    __forceinline void PushBack(const Entry_1412E2B60& tValue);
};

__forceinline void Vector_1412E2B60::PushBack(const Entry_1412E2B60& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1412E2B60* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

class __declspec(novtable) Counts_1412E2B60
{
public:
    Counts_1412E2B60() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* void_vtable();   // 0x0000000140078600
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
static __forceinline Counts_1412E2B60* Take(Counts_1412E2B60*& a, Counts_1412E2B60* b) { Counts_1412E2B60* const p = a; a = b; return p; }
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    Counts_1412E2B60* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, Counts_1412E2B60* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        Counts_1412E2B60* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        pObject = o.pObject;
        o.pObject = nullptr;
        Counts_1412E2B60* const pOld = Take(pRefCount, o.pRefCount);
        o.pRefCount = nullptr;
        if (pOld)
            pOld->Release();
        return *this;
    }
};


// Two texts of an entry.
extern const char g_000000014170B588[];   // 0x000000014170B588
struct Texts_1412E2B60
{
    Text_141311330 tFirst;                  // 0x00
    Text_141311330 tSecond;                 // 0x28
};
struct Item_1412E2B60
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable store
    union { Texts_1412E2B60 tTexts; };                // 0x08

    __forceinline Item_1412E2B60()
    {
        pVtbl = g_000000014170B588;
        ::new (&tTexts.tFirst) Text_141311330();
        ::new (&tTexts.tSecond) Text_141311330();
    }

    __forceinline ~Item_1412E2B60() {}
};
struct CountedItem_1412E2B60 : Counts_1412E2B60
{
    union { Item_1412E2B60 tObject; };                // 0x10

    __forceinline CountedItem_1412E2B60() : tObject() {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400786B0
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};
__forceinline SharedRef<Item_1412E2B60> MakeItem()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(CountedItem_1412E2B60), 0x10);
    CountedItem_1412E2B60* const pCounted = pMemory ? ::new (pMemory) CountedItem_1412E2B60 : nullptr;

    return SharedRef<Item_1412E2B60>(&pCounted->tObject, pCounted);
}
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Set_1412AE570;
void sub_00000001412AE570(Set_1412AE570* pMap, unsigned long long nRequested);   // 0x00000001412AE570
struct Pair_1412E2B60
{
    Text_141311330 tKey;                    // 0x00
    SharedRef<Item_1412E2B60> tValue;                 // 0x28

    __forceinline Pair_1412E2B60(const Text_141311330& t) : tKey(t), tValue() {}
};
struct Node_1412E2B60
{
    Node_1412E2B60* pNext;                            // 0x00
    Pair_1412E2B60 tPair;                             // 0x08
};
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_00000001412E35E0(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x00000001412E35E0
bool sub_00000001412E3670(Set_1412AE570* pHash);   // 0x00000001412E3670
struct ItemMap_1412E2B60
{
    unsigned long long nBuckets;            // 0x00
    Node_1412E2B60** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Node_1412E2B60* Insert(Node_1412E2B60** ppBucket, const Text_141311330& tKey)
    {
        Node_1412E2B60* const pNode = (Node_1412E2B60*)Vector_1412E2B60::Allocate(sizeof(Node_1412E2B60), 16);
        pNode->pNext = *ppBucket;
        ::new (&pNode->tPair) Pair_1412E2B60(tKey);
        *ppBucket = pNode;
        ++nSize;
        sub_00000001412E3670((Set_1412AE570*)this);
        return pNode;
    }
    __forceinline SharedRef<Item_1412E2B60>& operator[](const Text_141311330& tKey)
    {
        Node_1412E2B60** pTable = ppBuckets;
        if (!pTable)
        {
            sub_00000001412AE570((Set_1412AE570*)this, nBuckets);
            pTable = ppBuckets;
        }

        Node_1412E2B60** const ppBucket = &pTable[sub_000000014005F960(tKey.pData, tKey.nSize) & (nBuckets - 1)];
        Node_1412E2B60* const pFound = *(Node_1412E2B60**)sub_00000001412E35E0(0, (Node_140C2E2D0**)ppBucket, (const String_140C2E2D0*)&tKey);

        if (!pFound)
            return Insert(ppBucket, tKey)->tPair.tValue;
        return pFound->tPair.tValue;
    }
};
// What the server says about an entry.
struct Info_1412E2B60
{
    char a00[0x38];
    const Text_141311330* pFirst;           // 0x38
    const Text_141311330* pSecond;          // 0x40
};
struct Items_1412E2B60
{
    Vector_1412E2B60 tInOrder;              // 0x00
    ItemMap_1412E2B60 tByName;                        // 0x18

    void Set(Text_141311330 tName, const Info_1412E2B60* pInfo);
};

// Takes over an entry's texts; an entry that isn't there yet is made and listed.
// 0x00000001412E2B60
void Items_1412E2B60::Set(Text_141311330 tName, const Info_1412E2B60* pInfo)
{
    SharedRef<Item_1412E2B60>& tItem = tByName[tName];
    if (!tItem.pObject)
    {
        tItem = MakeItem();

        Item_1412E2B60* const pNew = tItem.pObject;
        tInOrder.PushBack(pNew);
    }
    Item_1412E2B60* const pItem = tItem.pObject;
    ((String_1400357E0*)&pItem->tTexts.tFirst)->assign(pInfo->pFirst->pData, pInfo->pFirst->nSize);
    ((String_1400357E0*)&pItem->tTexts.tSecond)->assign(pInfo->pSecond->pData, pInfo->pSecond->nSize);
}
