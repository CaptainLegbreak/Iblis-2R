using U64 = unsigned long long;
struct Allocator_140B2E440 { virtual void Slot0(); virtual void* Alloc(U64, U64); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };

struct Value_140B60050
{
    U64 nFirst;
    U64 nSecond;
};

struct Index_140B2E440
{
    unsigned* pBuckets;                     // 0x00
    Value_140B60050* pEntries;              // 0x08
    unsigned* pNext;                        // 0x10
    Allocator_140B2E440* pAllocator;        // 0x18
    unsigned nBuckets;                      // 0x20
    unsigned nCount;                        // 0x24
    unsigned nCapacity;                     // 0x28
};
void sub_0000000140B2E440(Index_140B2E440*, unsigned);   // 0x0000000140B2E440
Value_140B60050* sub_0000000140B60050(Index_140B2E440* self, unsigned bucket);   // 0x0000000140B60050

struct InsertResult_140B63E60
{
    Value_140B60050* pEntry;   // 0x00
    bool bInserted;            // 0x08
};

static inline U64 Hash_140B63E60(U64 k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

// Sets the value for a key, adding the entry (and growing the bucket array when the entries outnumber the buckets)
// when the key is new; reports the entry and whether it was added.
// 0x0000000140B63E60
InsertResult_140B63E60* sub_0000000140B63E60(Index_140B2E440* self, InsertResult_140B63E60* pResult, const U64* pKey, const U64* pValue)
{
    unsigned bucket = (unsigned)Hash_140B63E60(*pKey) & (self->nBuckets - 1);
    if (self->pBuckets)
    {
        for (unsigned i = self->pBuckets[bucket]; i != 0xFFFFFFFF; i = self->pNext[i])
        {
            if (self->pEntries[i].nFirst == *pKey)
            {
                Value_140B60050* pEntry = &self->pEntries[i];
                U64 nValue = *pValue;
                pResult->bInserted = false;
                pResult->pEntry = pEntry;
                pEntry->nSecond = nValue;
                return pResult;
            }
        }
    }
    Value_140B60050* pEntry = sub_0000000140B60050(self, bucket);
    pEntry->nFirst = *pKey;
    pEntry->nSecond = *pValue;
    if (self->nCount > self->nBuckets)
        sub_0000000140B2E440(self, self->nBuckets * 2);
    pResult->pEntry = pEntry;
    pResult->bInserted = true;
    return pResult;
}
