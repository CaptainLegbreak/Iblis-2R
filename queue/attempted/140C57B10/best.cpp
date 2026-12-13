struct Node_140C57B10
{
    Node_140C57B10* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
    void* pValue;                   // 0x10
};

struct Map_140C57B10
{
    char aPad00[0x38];
    unsigned long long nBucketCount;    // 0x38
    Node_140C57B10** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199FB28;   // 0x000000014199FB28

inline unsigned long long Mix_140C57B10(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xff51afd7ed558ccdull;
    nKey ^= nKey >> 33;
    nKey *= 0xc4ceb9fe1a85ec53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Returns the value stored for the current key (the key is always present).
// 0x0000000140C57B10
void* sub_0000000140C57B10(Map_140C57B10* pMap)
{
    unsigned long long nKey = g_000000014199FB28;
    unsigned long long nMask = pMap->nBucketCount - 1;
    Node_140C57B10* pNode = pMap->ppBuckets[nMask & Mix_140C57B10(nKey)];
    while (nKey != pNode->nKey)
        pNode = pNode->pNext;
    return pNode->pValue;
}
