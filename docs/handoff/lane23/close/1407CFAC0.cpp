// iblis: std:c++17
// Takes a user off a model's entry. With the last one the entry leaves the table, and what it held goes once the lock
// is free again.
#include <new>

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2Inner14052D5E0Strc;
void sub_000000014052D5E0(D2Inner14052D5E0Strc** ppElement);   // 0x000000014052D5E0
struct Array_00000001407D2C10;
__declspec(noalias) void sub_00000001407D2C10(Array_00000001407D2C10* pArray);   // 0x00000001407D2C10

struct Ref_1407CFAC0
{
    D2Inner14052D5E0Strc* p;                // 0x00

    __forceinline Ref_1407CFAC0(Ref_1407CFAC0&& t) { p = t.p; t.p = nullptr; }

};
// An array of references; it doesn't own its storage when the top bit of the capacity is set.
__forceinline void CountText(const char* szText)
{
    unsigned long long nLength = 0;
    while (szText[nLength])
        ++nLength;
}

struct MoveIterator
{
    Ref_1407CFAC0* p;
    MoveIterator(Ref_1407CFAC0* pItem) : p(pItem) {}
    Ref_1407CFAC0&& operator*() const { return static_cast<Ref_1407CFAC0&&>(*p); }
    MoveIterator& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator& t) const { return p != t.p; }
    long long operator-(const MoveIterator& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator tBegin, MoveIterator tEnd, Ref_1407CFAC0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Ref_1407CFAC0(*tBegin);
}

struct Array_1407CFAC0
{
    Ref_1407CFAC0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_1407CFAC0() : pData(nullptr), nSize(0) { reinterpret_cast<unsigned long long*>(this)[2] = 0; }
    __forceinline ~Array_1407CFAC0() { Destroy(); }
    __forceinline void Destroy() { sub_00000001407D2C10(reinterpret_cast<Array_00000001407D2C10*>(this)); }
    __forceinline Ref_1407CFAC0* begin() const { return pData; }
    __forceinline Ref_1407CFAC0* end() const { return pData + nSize; }
    __forceinline Ref_1407CFAC0& At(unsigned long long i) const { return pData[i]; }
    __forceinline void Clear()
    {
        for (Ref_1407CFAC0& t : *this)
            sub_000000014052D5E0(&t.p);
        nSize = 0;
    }
    __forceinline void Assign(const MoveIterator& tBegin, const MoveIterator& tEnd)
    {
        const unsigned long long nCount = tEnd - tBegin;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = static_cast<Ref_1407CFAC0*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(Ref_1407CFAC0), 16));
            for (int nOnce = 1; nOnce; --nOnce) {}
            bNotOwned = 0;
            nCapacity = nCount;
        }
        for (int nOnce = 1; nOnce; --nOnce) {}
        CopyRange(tBegin, tEnd, begin());
        nSize = nCount;
    }
    __forceinline Array_1407CFAC0& operator=(Array_1407CFAC0&& tOther)
    {
        if (this != &tOther)
        {
            Destroy();
            Ref_1407CFAC0* pItems = tOther.pData;
            const unsigned long long nItems = tOther.nSize;
            if (!tOther.bNotOwned)
            {
                pData = pItems;
                nSize = nItems;
                nCapacity = tOther.nCapacity;
                bNotOwned = 0;
                tOther.pData = nullptr;
                tOther.nSize = 0;
                tOther.nCapacity = 0;
            }
            else
                Assign(MoveIterator(tOther.pData), MoveIterator(tOther.pData + tOther.nSize));
        }
        return *this;
    }
};

struct Object_1407CFF00
{
    ~Object_1407CFF00();   // 0x00000001407CFF00
};
struct alignas(8) Lists_1407CFDD0
{
    Lists_1407CFDD0();   // 0x00000001407CFDD0
    __forceinline ~Lists_1407CFDD0() { reinterpret_cast<Object_1407CFF00*>(this)->~Object_1407CFF00(); }
    Lists_1407CFDD0& sub_00000001407CFFD0(Lists_1407CFDD0&& t);   // 0x00000001407CFFD0
    __forceinline Lists_1407CFDD0& operator=(Lists_1407CFDD0&& t) { return sub_00000001407CFFD0(static_cast<Lists_1407CFDD0&&>(t)); }
    char a[0xE30];
};
struct Object_1407CFAC0
{
    unsigned int nHash;                     // 0x000
    Lists_1407CFDD0 tLists;                 // 0x008
    long volatile nUsers;                   // 0xE38
    Array_1407CFAC0 tWaiting;               // 0xE40
};
struct Held
{
    Lists_1407CFDD0 tLists;
    Array_1407CFAC0 tWaiting;
};

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_1407D18D0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_1407CFAC0* pValue;               // 0x10
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14007C1C0
{
};
extern BlzHashTable g_0000000141C1C3D0;   // 0x0000000141C1C3D0
extern void* g_0000000141CFB090;   // 0x0000000141CFB090
struct Pool_140B4DDE0;
extern Pool_140B4DDE0 g_0000000141D5BE90;   // 0x0000000141D5BE90
void sub_0000000140B4DDE0(void* pPool, char* pObject);   // 0x0000000140B4DDE0

struct Iterator
{
    UIntHashNode_14007C1C0* pNode;
    UIntHashNode_14007C1C0** ppBucket;
};
__forceinline unsigned long long HashOf(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}
template <class T> __forceinline UIntHashNode_14007C1C0** Walk(UIntHashNode_14007C1C0** ppSlot, T nKey)
{
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    return ppSlot;
}
__forceinline void Get(Iterator* pOut, UIntHashNode_14007C1C0** ppBucket, UIntHashNode_14007C1C0** ppSlot) { pOut->ppBucket = ppBucket; pOut->pNode = *ppSlot; }
__forceinline UIntHashNode_14007C1C0* Find(UIntHashTable_14007C1C0* pMap, unsigned int nKey, UIntHashNode_14007C1C0**& ppBucketOut)
{
    if (pMap->ppBuckets)
    {
        const unsigned long long nIndex = HashOf(nKey) & (pMap->nBucketCount - 1);
        UIntHashNode_14007C1C0** const ppSlot = Walk<unsigned int>(&pMap->ppBuckets[nIndex], nKey);
        if (UIntHashNode_14007C1C0* const pNode = *ppSlot)
        {
            ppBucketOut = &pMap->ppBuckets[nIndex];
            return pNode;
        }
    }
    return nullptr;
}
__forceinline void Erase(UIntHashTable_14007C1C0* pMap, const Iterator& t)
{
    UIntHashNode_14007C1C0** ppSlot = t.ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; )
    {
        UIntHashNode_14007C1C0* pNext = pNode->pNext;
        if (pNode == t.pNode)
        {
            sub_0000000140B3AC60()->Free(pNode);
            *ppSlot = pNext;
            --pMap->nSize;
            break;
        }
        ppSlot = &pNode->pNext;
        pNode = pNext;
    }
}

__forceinline void Erase2(UIntHashTable_14007C1C0* pMap, void* pWhat, UIntHashNode_14007C1C0** ppSlot)
{
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; )
    {
        UIntHashNode_14007C1C0* pNext = pNode->pNext;
        if (pNode == pWhat)
        {
            sub_0000000140B3AC60()->Free(pNode);
            *ppSlot = pNext;
            --pMap->nSize;
            break;
        }
        ppSlot = &pNode->pNext;
        pNode = pNext;
    }
}

// 0x00000001407CFAC0
void sub_00000001407CFAC0(int nHash)
{
    const unsigned int nKey = nHash;
    Lists_1407CFDD0 tLists;
    Array_1407CFAC0 tWaiting;
    AcquireSRWLockExclusive(&g_0000000141CFB090);
    UIntHashNode_14007C1C0** ppBucket;
    UIntHashNode_14007C1C0* const pFound = Find(&g_0000000141C1C3D0, nKey, ppBucket);
    if (!pFound)
    {
        ReleaseSRWLockExclusive(&g_0000000141CFB090);
        return;
    }
    Node_1407D18D0* pNode = reinterpret_cast<Node_1407D18D0*>(pFound);
    if (_InterlockedExchangeAdd(&pNode->pValue->nUsers, -1) == 1)
    {
        Object_1407CFAC0* pObject = pNode->pValue;
        tWaiting = static_cast<Array_1407CFAC0&&>(pObject->tWaiting);
        tLists = static_cast<Lists_1407CFDD0&&>(pObject->tLists);
        Erase(&g_0000000141C1C3D0, Iterator{ pFound, ppBucket });
        pObject->~Object_1407CFAC0();
        sub_0000000140B4DDE0(&g_0000000141D5BE90, reinterpret_cast<char*>(pObject));
    }
    ReleaseSRWLockExclusive(&g_0000000141CFB090);
    tWaiting.Clear();
}
