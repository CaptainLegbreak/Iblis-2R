#include <new>

struct Allocator_140B489D0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Inner_140B489D0
{
    void* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C

    Inner_140B489D0() : p00(nullptr), n08(0), n0C(0) {}
};
struct Value_140B489D0
{
    Inner_140B489D0 t;
};
struct Entry_140B489D0
{
    unsigned int nKey;                      // 0x00
    Value_140B489D0 tValue;                        // 0x08
};

struct InsertResult_140B489D0
{
    Entry_140B489D0* pEntry;                // 0x00
    bool bInserted;                         // 0x08

    InsertResult_140B489D0() {}
    InsertResult_140B489D0(Entry_140B489D0* pWhere, bool bNew)
        : pEntry(pWhere), bInserted(bNew)
    {
    }
};

template <class T>
inline T* AllocArray_140B489D0(Allocator_140B489D0* pAllocator, unsigned long long nCount)
{
    return static_cast<T*>(pAllocator->Alloc(nCount * sizeof(T), 16));
}

static inline unsigned int Hash_140B489D0(unsigned int k)
{
    k ^= k >> 16;
    k *= 0x85EBCA6B;
    k ^= k >> 13;
    k *= 0xC2B2AE35;
    k ^= k >> 16;
    return k;
}

struct HashMap_140B464B0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B489D0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B489D0* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    InsertResult_140B489D0* Insert(InsertResult_140B489D0* pResult, const unsigned int& rKey);
    void Grow(unsigned int nNewCapacity);
};
void sub_0000000140B46750(HashMap_140B464B0* pThis, unsigned int nBuckets);   // 0x0000000140B46750

// Moves the entries and their links into bigger arrays.
inline void HashMap_140B464B0::Grow(unsigned int nNewCapacity)
{
    if (pBuckets == nullptr)
        sub_0000000140B46750(this, nBuckets);
    if (nNewCapacity < 8)
        nNewCapacity = 8;
    Entry_140B489D0* pNewEntries = (Entry_140B489D0*)pAllocator->Alloc(nNewCapacity * sizeof(Entry_140B489D0), 16);
    Allocator_140B489D0* pA = pAllocator;
    unsigned int* pNewNext = (unsigned int*)pA->Alloc(nNewCapacity * sizeof(unsigned int), 16);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pNewEntries[i] = pEntries[i];
        pNewNext[i] = pNext[i];
    }
    pAllocator->Free(pEntries);
    pAllocator->Free(pNext);
    pEntries = pNewEntries;
    pNext = pNewNext;
    nCapacity = nNewCapacity;
}

// Adds the key; the result says where and whether the key is new. The bucket count doubles when the
// entries outnumber it.
// 0x0000000140B489D0
InsertResult_140B489D0* HashMap_140B464B0::Insert(InsertResult_140B489D0* pResult, const unsigned int& rKey)
{
    unsigned int nSlot = Hash_140B489D0(rKey) & (nBuckets - 1);
    if (pBuckets)
    {
        for (unsigned int n = pBuckets[nSlot]; n != 0xFFFFFFFF; n = pNext[n])
        {
            if (pEntries[n].nKey == rKey)
            {
                Entry_140B489D0* pFound = pEntries + n;
                pResult->pEntry = pFound;
                pResult->bInserted = false;
                return pResult;
            }
        }
    }
    unsigned int nIndex = nCount;
    unsigned int nOld = nCapacity;
    if (nIndex == nOld)
        Grow(nOld * 2);
    pNext[nIndex] = pBuckets[nSlot];
    pBuckets[nSlot] = nIndex;
    ++nCount;
    Entry_140B489D0* pEntry = &pEntries[nIndex];
    pEntry->nKey = rKey;
    new (&pEntry->tValue) Value_140B489D0();
    if (nCount > nBuckets)
        sub_0000000140B46750(this, nBuckets * 2);
    pResult->pEntry = pEntry;
    pResult->bInserted = true;
    return pResult;
}
