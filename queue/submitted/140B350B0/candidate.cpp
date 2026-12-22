// Moves another index-chained hash set into this one: with the same allocator its storage is taken over; otherwise
// this set is sized like the other (0x140B35210) and each of its keys is inserted.
struct IAllocator_140B35450
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B35450
{
    unsigned int nKey;                      // 0x00
};

// A hash map chained through index lists (0x140B35450): entries and their next links grow together.
struct HashMap_140B35450
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B35450* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140B35450* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    void Rehash(unsigned int nBuckets);   // 0x0000000140B35450
    Entry_140B35450* NewEntry(unsigned int nBucket);   // 0x0000000140B35320
    void sub_0000000140B350B0(HashMap_140B35450& tOther);
};

struct Table_140B35210;
void sub_0000000140B35210(Table_140B35210* pTable, unsigned int nBuckets, unsigned int nCapacity);   // 0x0000000140B35210

static __forceinline unsigned int Hash_140B350B0(unsigned int nKey)
{
    unsigned int h = nKey;
    h ^= h >> 16;
    h *= 0x85EBCA6B;
    h ^= h >> 13;
    h *= 0xC2B2AE35;
    h ^= h >> 16;
    return h;
}

// 0x0000000140B350B0
void HashMap_140B35450::sub_0000000140B350B0(HashMap_140B35450& tOther)
{
    if (pAllocator == tOther.pAllocator)
    {
        unsigned int* pOtherBuckets = tOther.pBuckets;
        tOther.pBuckets = nullptr;
        pBuckets = pOtherBuckets;
        Entry_140B35450* pOtherEntries = tOther.pEntries;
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
        sub_0000000140B35210((Table_140B35210*)this, tOther.nBucketCount, tOther.nCapacity);
        for (unsigned int i = 0; i < tOther.nCount; ++i)
        {
            const Entry_140B35450& tEntry = tOther.pEntries[i];
            unsigned int nKey = tEntry.nKey;
            unsigned int nBucket = Hash_140B350B0(nKey) & (nBucketCount - 1);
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
