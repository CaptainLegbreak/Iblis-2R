// blz hash table: grows the table (rehash to twice the buckets, 0x140187E00) when its load factor exceeds the
// maximum; returns whether it did.

struct BlzIntHashNode;

struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                        // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_0000000140187E00_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140187E00

// 0x0000000140187C00
bool sub_0000000140187C00(BlzIntHashTable* pMap)
{
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
    {
        sub_0000000140187E00_Rehash(pMap, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}
