struct Node_140A1DA90
{
    Node_140A1DA90* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    char tValue[1];                         // 0x10
};

struct Map_140A1DA90
{
    unsigned long long nBuckets;            // 0x00
    Node_140A1DA90** ppBuckets;             // 0x08
    char pad0x10[0x20];
};

struct Owner_140A1DA90
{
    char pad0x00[0xD0];
    Map_140A1DA90 aMaps[1];                 // 0xD0
};

// The 64-bit finalizer of MurmurHash3.
inline unsigned long long HashKey(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Returns the value stored under nKey in map nMap, or null.
// 0x0000000140A1DA90
void* sub_0000000140A1DA90(Owner_140A1DA90* pOwner, unsigned long long nKey, unsigned char nMap)
{
    Map_140A1DA90* pMap = &pOwner->aMaps[nMap];
    if (pMap->ppBuckets)
    {
        Node_140A1DA90** ppNode = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBuckets - 1)];
        for (Node_140A1DA90* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        if (*ppNode)
            return (*ppNode)->tValue;
    }
    return nullptr;
}
