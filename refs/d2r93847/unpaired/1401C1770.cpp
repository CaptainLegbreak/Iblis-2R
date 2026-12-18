// 0x00000001401C1770  blz hash table
// D2R-only (loot filter): a blz::unordered container's grow check: when size / bucket count exceeds the maximum
// load factor (+0x18), rehashes to twice the buckets (1400EA6E0) and says so.

struct D2HashTableStrc
{
    unsigned long long nBucketCount;                   // +0x00
    void* pBuckets;                                    // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_00000001400EA6E0(D2HashTableStrc* pTable, unsigned long long nBucketCount);   // 0x00000001400EA6E0

// 0x00000001401C1770
bool sub_00000001401C1770(D2HashTableStrc* pTable)
{
    if (static_cast<float>(pTable->nSize) / static_cast<float>(pTable->nBucketCount) > pTable->fMaxLoadFactor)
    {
        sub_00000001400EA6E0(pTable, pTable->nBucketCount * 2);
        return true;
    }
    return false;
}
