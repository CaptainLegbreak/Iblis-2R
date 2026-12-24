// Moves another index-chained hash set into this one: with the same allocator its storage is taken over; otherwise
// this set is sized like the other (0x140ABB250) and each of its keys is inserted.
struct IAllocator_140ABB490
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140ABB490
{
    unsigned int nKey;                      // 0x00
};

// A hash map chained through index lists (0x140ABB490): entries and their next links grow together.
struct HashMap_140ABB490
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140ABB490* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140ABB490* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    void Rehash(unsigned int nBuckets);   // 0x0000000140ABB490
    Entry_140ABB490* NewEntry(unsigned int nBucket);   // 0x0000000140ABB360
    void sub_0000000140ABB0F0(HashMap_140ABB490& tOther);
};

struct Table_140ABB250;
void sub_0000000140ABB250(Table_140ABB250* pTable, unsigned int nBuckets, unsigned int nCapacity);   // 0x0000000140ABB250

static __forceinline unsigned int Hash_140ABB0F0(unsigned int nKey)
{
    unsigned int h = nKey;
    h ^= h >> 16;
    h *= 0x85EBCA6B;
    h ^= h >> 13;
    h *= 0xC2B2AE35;
    h ^= h >> 16;
    return h;
}

// 0x0000000140ABB0F0
void HashMap_140ABB490::sub_0000000140ABB0F0(HashMap_140ABB490& tOther)
{
    if (pAllocator == tOther.pAllocator)
    {
        unsigned int* pOtherBuckets = tOther.pBuckets;
        tOther.pBuckets = nullptr;
        pBuckets = pOtherBuckets;
        Entry_140ABB490* pOtherEntries = tOther.pEntries;
        tOther.pEntries = nullptr;
        pEntries = pOtherEntries;
        unsigned int* pOtherNext = tOther.pNext;
        tOther.pNext = nullptr;
        pNext = pOtherNext;
        nBucketCount = tOther.nBucketCount;
        unsigned int nOtherCount = tOther.nCount;
        tOther.nCount = 0;
        nCount = nOtherCount;
        unsigned int nOtherCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        nCapacity = nOtherCapacity;
        return;
    }

    if (tOther.pBuckets)
    {
        sub_0000000140ABB250((Table_140ABB250*)this, tOther.nBucketCount, tOther.nCapacity);
        for (unsigned int i = 0; i < tOther.nCount; ++i)
        {
            const Entry_140ABB490& tEntry = tOther.pEntries[i];
            unsigned int nKey = tEntry.nKey;
            unsigned int nBucket = Hash_140ABB0F0(nKey) & (nBucketCount - 1);
            if (pBuckets)
            {
                bool bFound = false;
                for (unsigned int nIndex = pBuckets[nBucket]; nIndex != 0xFFFFFFFF; nIndex = pNext[nIndex])
                {
                    if (pEntries[nIndex].nKey == nKey)
                    {
                        bFound = true;
                        break;
                    }
                }
                if (bFound)
                    continue;
            }
            NewEntry(nBucket)->nKey = tEntry.nKey;
            if (nCount > nBucketCount)
                Rehash(nBucketCount * 2);
        }
        return;
    }

    nBucketCount = 0;
    nCount = 0;
    nCapacity = 0;
    nBucketCount = tOther.nBucketCount;
}
