// iblis: std:c++17
struct Allocator_140B2E440
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Entry_140B2E440
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08
};

struct InsertResult_140B75BD0
{
    Entry_140B2E440* pEntry;                // 0x00
    bool bInserted;                         // 0x08

    InsertResult_140B75BD0() {}
    InsertResult_140B75BD0(Entry_140B2E440* pWhere, bool bNew)
        : pEntry(pWhere), bInserted(bNew)
    {
    }
};

template <class T>
inline T* AllocArray_140B75BD0(Allocator_140B2E440* pAllocator, unsigned long long nCount)
{
    return static_cast<T*>(pAllocator->Alloc(nCount * sizeof(T), 16));
}

static inline unsigned long long Hash_140B2E440(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

struct Index_140B2E440
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B2E440* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B2E440* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    InsertResult_140B75BD0* InsertOrAssign(InsertResult_140B75BD0* pResult, const unsigned long long& rKey, void* const& rValue);
    void Grow(unsigned int nNewCapacity);
};
void sub_0000000140B2E440(Index_140B2E440* pThis, unsigned int nBuckets);   // 0x0000000140B2E440

// Moves the entries and their links into bigger arrays.
inline void Index_140B2E440::Grow(unsigned int nNewCapacity)
{
    if (pBuckets == nullptr)
        sub_0000000140B2E440(this, nBuckets);
    if (nNewCapacity < 8)
        nNewCapacity = 8;
    unsigned long long nEntryBytes = nNewCapacity * sizeof(Entry_140B2E440);
    Entry_140B2E440* pNewEntries = (Entry_140B2E440*)pAllocator->Alloc(nEntryBytes, 16);
    unsigned long long nNextBytes = nNewCapacity * sizeof(unsigned int);
    unsigned int* pNewNext = (unsigned int*)pAllocator->Alloc(nNextBytes, 16);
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

// Stores the value under the key; the result says where and whether the key is new. The bucket count doubles when the
// entries outnumber it.
// 0x0000000140B75BD0
// non-original: __restrict, gives the original's order of loads and stores
InsertResult_140B75BD0* Index_140B2E440::InsertOrAssign(InsertResult_140B75BD0* __restrict pResult, const unsigned long long& rKey, void* const& rValue)
{
    unsigned int nSlot = (unsigned int)Hash_140B2E440(rKey) & (nBuckets - 1);
    if (pBuckets)
    {
        for (unsigned int n = pBuckets[nSlot]; n != 0xFFFFFFFF; n = pNext[n])
        {
            if (pEntries[n].nKey == rKey)
            {
                Entry_140B2E440* pFound = pEntries + n;
                pFound->pValue = rValue;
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
    Entry_140B2E440* pEntry = &pEntries[nIndex];
    pEntry->nKey = rKey;
    pEntry->pValue = rValue;
    if (nCount > nBuckets)
        sub_0000000140B2E440(this, nBuckets * 2);
    pResult->pEntry = pEntry;
    pResult->bInserted = true;
    return pResult;
}
