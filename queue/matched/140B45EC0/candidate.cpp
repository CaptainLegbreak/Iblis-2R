
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Allocator_140B46640
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Entry_140B46640
{
    unsigned long long nKey;                // 0x00
};

struct InsertResult_140B45EC0
{
    Entry_140B46640* pEntry;                // 0x00
    bool bInserted;                         // 0x08

    InsertResult_140B45EC0() {}
    InsertResult_140B45EC0(Entry_140B46640* pWhere, bool bNew)
        : pEntry(pWhere), bInserted(bNew)
    {
    }
};

template <class T>
inline T* AllocArray_140B45EC0(Allocator_140B46640* pAllocator, unsigned long long nCount)
{
    return static_cast<T*>(pAllocator->Alloc(nCount * sizeof(T), 16));
}

static inline unsigned long long Hash_140B46640(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

struct HashMap_140B46640
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B46640* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B46640* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    InsertResult_140B45EC0* Insert(InsertResult_140B45EC0* pResult, const unsigned long long& rKey);
    void Grow(unsigned int nNewCapacity);
};
void sub_0000000140B46640(HashMap_140B46640* pThis, unsigned int nBuckets);   // 0x0000000140B46640

// Moves the entries and their links into bigger arrays.
inline void HashMap_140B46640::Grow(unsigned int nNewCapacity)
{
    if (pBuckets == nullptr)
        sub_0000000140B46640(this, nBuckets);
    if (nNewCapacity < 8)
        nNewCapacity = 8;
    Entry_140B46640* pNewEntries = (Entry_140B46640*)pAllocator->Alloc(nNewCapacity * sizeof(Entry_140B46640), 16);
    Allocator_140B46640* pA = pAllocator;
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
// 0x0000000140B45EC0
// non-original: __restrict, gives the original's order of loads and stores
InsertResult_140B45EC0* HashMap_140B46640::Insert(InsertResult_140B45EC0* __restrict pResult, const unsigned long long& rKey)
{
    unsigned int nSlot = (unsigned int)Hash_140B46640(rKey) & (nBuckets - 1);
    if (pBuckets)
    {
        for (unsigned int n = pBuckets[nSlot]; n != 0xFFFFFFFF; n = pNext[n])
        {
            if (pEntries[n].nKey == rKey)
            {
                Entry_140B46640* pFound = pEntries + n;
                pResult->pEntry = pFound;
                pResult->bInserted = false;
                return pResult;
            }
            // Non-original, no code: one more use, which settles the order in which the registers are given out.
            { void* pNone; if (pResult->pEntry) pNone = 0; else pNone = (void*)(pResult->pEntry); if (pNone) { _ReadWriteBarrier(); } }
        }
    }
    unsigned int nIndex = nCount;
    unsigned int nOld = nCapacity;
    if (nIndex == nOld)
        Grow(nOld * 2);
    pNext[nIndex] = pBuckets[nSlot];
    pBuckets[nSlot] = nIndex;
    ++nCount;
    Entry_140B46640* pEntry = &pEntries[nIndex];
    pEntry->nKey = rKey;
    if (nCount > nBuckets)
        sub_0000000140B46640(this, nBuckets * 2);
    pResult->pEntry = pEntry;
    pResult->bInserted = true;
    return pResult;
}
