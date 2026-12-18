// Hash table constructor: 8 buckets, empty, maximum load factor 1.0, then 0x141B57E30 sets it up. Written from the
// disassembly.

struct sub_0000000141B57BD0_Table
{
    unsigned long long nBucketCount;                 // +0x00
    void* pFirst;                                    // +0x08
    void* pBuckets;                                  // +0x10
    float fMaxLoadFactor;                            // +0x18
};

void sub_0000000141B57E30(sub_0000000141B57BD0_Table* pTable);   // 0x0000000141B57E30

// 0x0000000141B57BD0
sub_0000000141B57BD0_Table* sub_0000000141B57BD0(sub_0000000141B57BD0_Table* pTable)
{
    pTable->nBucketCount = 8;
    pTable->pBuckets = nullptr;
    pTable->pFirst = nullptr;
    pTable->fMaxLoadFactor = 1.0f;
    sub_0000000141B57E30(pTable);
    return pTable;
}
