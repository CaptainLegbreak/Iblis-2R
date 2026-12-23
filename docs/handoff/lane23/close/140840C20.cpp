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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2Inner14059BF10Strc;
void sub_000000014059BF10(D2Inner14059BF10Strc** ppElement);   // 0x000000014059BF10
struct Array_0000000140843D80;
__declspec(noalias) void sub_0000000140843D80(Array_0000000140843D80* pArray);   // 0x0000000140843D80

struct Ref_140840C20
{
    D2Inner14059BF10Strc* p;                // 0x00

    __forceinline Ref_140840C20(Ref_140840C20&& t) { p = t.p; t.p = nullptr; }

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
    Ref_140840C20* p;
    MoveIterator(Ref_140840C20* pItem) : p(pItem) {}
    Ref_140840C20&& operator*() const { return static_cast<Ref_140840C20&&>(*p); }
    MoveIterator& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator& t) const { return p != t.p; }
    long long operator-(const MoveIterator& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator tBegin, MoveIterator tEnd, Ref_140840C20* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Ref_140840C20(*tBegin);
}

struct Array_140840C20
{
    Ref_140840C20* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_140840C20() : pData(nullptr), nSize(0) { reinterpret_cast<unsigned long long*>(this)[2] = 0; }
    __forceinline ~Array_140840C20() { Destroy(); }
    __forceinline void Destroy() { sub_0000000140843D80(reinterpret_cast<Array_0000000140843D80*>(this)); }
    __forceinline Ref_140840C20* begin() const { return pData; }
    __forceinline Ref_140840C20* end() const { return pData + nSize; }
    __forceinline Ref_140840C20& At(unsigned long long i) const { return pData[i]; }
    __forceinline void Clear()
    {
        for (Ref_140840C20& t : *this)
            sub_000000014059BF10(&t.p);
        nSize = 0;
    }
    __forceinline void Assign(const MoveIterator& tBegin, const MoveIterator& tEnd)
    {
        const unsigned long long nCount = tEnd - tBegin;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = static_cast<Ref_140840C20*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Ref_140840C20), 16));
            for (int nOnce = 1; nOnce; --nOnce) {}
            bNotOwned = 0;
            nCapacity = nCount;
        }
        for (int nOnce = 1; nOnce; --nOnce) {}
        CopyRange(tBegin, tEnd, begin());
        nSize = nCount;
    }
    __forceinline Array_140840C20& operator=(Array_140840C20&& tOther)
    {
        if (this != &tOther)
        {
            Destroy();
            Ref_140840C20* pItems = tOther.pData;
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

struct Object_140841060
{
    ~Object_140841060();   // 0x0000000140841060
};
struct alignas(8) Lists_140840F30
{
    Lists_140840F30();   // 0x0000000140840F30
    __forceinline ~Lists_140840F30() { reinterpret_cast<Object_140841060*>(this)->~Object_140841060(); }
    Lists_140840F30& sub_0000000140841130(Lists_140840F30&& t);   // 0x0000000140841130
    __forceinline Lists_140840F30& operator=(Lists_140840F30&& t) { return sub_0000000140841130(static_cast<Lists_140840F30&&>(t)); }
    char a[0xE30];
};
struct Object_140840C20
{
    unsigned int nHash;                     // 0x000
    Lists_140840F30 tLists;                 // 0x008
    long volatile nUsers;                   // 0xE38
    Array_140840C20 tWaiting;               // 0xE40
};
struct Held
{
    Lists_140840F30 tLists;
    Array_140840C20 tWaiting;
};

struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_140842A40
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_140840C20* pValue;               // 0x10
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14008B260
{
};
extern BlzHashTable g_0000000141D0B5A0;   // 0x0000000141D0B5A0
extern void* g_0000000141DEA298;   // 0x0000000141DEA298
struct Pool_140BC8180;
extern Pool_140BC8180 g_0000000141E4B140;   // 0x0000000141E4B140
void sub_0000000140BC8180(void* pPool, char* pObject);   // 0x0000000140BC8180

struct Iterator
{
    UIntHashNode_14008B260* pNode;
    UIntHashNode_14008B260** ppBucket;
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
template <class T> __forceinline UIntHashNode_14008B260** Walk(UIntHashNode_14008B260** ppSlot, T nKey)
{
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    return ppSlot;
}
__forceinline void Get(Iterator* pOut, UIntHashNode_14008B260** ppBucket, UIntHashNode_14008B260** ppSlot) { pOut->ppBucket = ppBucket; pOut->pNode = *ppSlot; }
__forceinline UIntHashNode_14008B260* Find(UIntHashTable_14008B260* pMap, unsigned int nKey, UIntHashNode_14008B260**& ppBucketOut)
{
    if (pMap->ppBuckets)
    {
        const unsigned long long nIndex = HashOf(nKey) & (pMap->nBucketCount - 1);
        UIntHashNode_14008B260** const ppSlot = Walk<unsigned int>(&pMap->ppBuckets[nIndex], nKey);
        if (UIntHashNode_14008B260* const pNode = *ppSlot)
        {
            ppBucketOut = &pMap->ppBuckets[nIndex];
            return pNode;
        }
    }
    return nullptr;
}
__forceinline void Erase(UIntHashTable_14008B260* pMap, const Iterator& t)
{
    UIntHashNode_14008B260** ppSlot = t.ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; )
    {
        UIntHashNode_14008B260* pNext = pNode->pNext;
        if (pNode == t.pNode)
        {
            sub_0000000140BB4BD0()->Free(pNode);
            *ppSlot = pNext;
            --pMap->nSize;
            break;
        }
        ppSlot = &pNode->pNext;
        pNode = pNext;
    }
}

__forceinline void Erase2(UIntHashTable_14008B260* pMap, void* pWhat, UIntHashNode_14008B260** ppSlot)
{
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; )
    {
        UIntHashNode_14008B260* pNext = pNode->pNext;
        if (pNode == pWhat)
        {
            sub_0000000140BB4BD0()->Free(pNode);
            *ppSlot = pNext;
            --pMap->nSize;
            break;
        }
        ppSlot = &pNode->pNext;
        pNode = pNext;
    }
}

// 0x0000000140840C20
void sub_0000000140840C20(int nHash)
{
    const unsigned int nKey = nHash;
    Lists_140840F30 tLists;
    Array_140840C20 tWaiting;
    AcquireSRWLockExclusive(&g_0000000141DEA298);
    UIntHashNode_14008B260** ppBucket;
    UIntHashNode_14008B260* const pFound = Find(&g_0000000141D0B5A0, nKey, ppBucket);
    if (!pFound)
    {
        ReleaseSRWLockExclusive(&g_0000000141DEA298);
        return;
    }
    Node_140842A40* pNode = reinterpret_cast<Node_140842A40*>(pFound);
    if (_InterlockedExchangeAdd(&pNode->pValue->nUsers, -1) == 1)
    {
        Object_140840C20* pObject = pNode->pValue;
        tWaiting = static_cast<Array_140840C20&&>(pObject->tWaiting);
        tLists = static_cast<Lists_140840F30&&>(pObject->tLists);
        Erase(&g_0000000141D0B5A0, Iterator{ pFound, ppBucket });
        pObject->~Object_140840C20();
        sub_0000000140BC8180(&g_0000000141E4B140, reinterpret_cast<char*>(pObject));
    }
    ReleaseSRWLockExclusive(&g_0000000141DEA298);
    tWaiting.Clear();
}
