// 0x00000001401C15F0  blz hash table
// D2R-only (loot filter): a blz::unordered container's grow check: when size / bucket count exceeds the maximum
// load factor (+0x18), rehashes to twice the buckets (1401C1F40) and says so.

struct D2HashTableStrc
{
    unsigned long long nBucketCount;                   // +0x00
    void* pBuckets;                                    // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_00000001401C1F40(D2HashTableStrc* pTable, unsigned long long nBucketCount);   // 0x00000001401C1F40

// 0x00000001401C15F0
bool sub_00000001401C15F0(D2HashTableStrc* pTable)
{
    if (static_cast<float>(pTable->nSize) / static_cast<float>(pTable->nBucketCount) > pTable->fMaxLoadFactor)
    {
        sub_00000001401C1F40(pTable, pTable->nBucketCount * 2);
        return true;
    }
    return false;
}
