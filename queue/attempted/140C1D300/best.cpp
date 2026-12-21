// Looks a key up in the service's map at +0x2F018 and returns its 64-bit value, or 0 when the map has no buckets
// or no such key. The key is an id, a type (0-3, anything else hashes as 0), a flag and an optional int.

struct Key_140C1D300
{
    unsigned long long nId;                 // 0x00
    unsigned char nType;                    // 0x08
    unsigned char bFlag;                    // 0x09
    int nValue;                             // 0x0C
    bool bHasValue;                         // 0x10
};

static __forceinline bool operator==(const Key_140C1D300& tLeft, const Key_140C1D300& tRight)
{
    if (tLeft.nId != tRight.nId || tLeft.nType != tRight.nType || tLeft.bFlag != tRight.bFlag)
        return false;
    if (tLeft.bHasValue && tRight.bHasValue)
        return tLeft.nValue == tRight.nValue;
    return tLeft.bHasValue == tRight.bHasValue;
}

static __forceinline unsigned long long HashKey_140C1D300(const Key_140C1D300& tKey)
{
    unsigned long long h = tKey.nId;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    h ^= h >> 33;
    h = (h << 4) | (tKey.nType <= 3 ? tKey.nType : 0);
    h = (h << 1) | tKey.bFlag;
    return (h << 4) | (long long)(tKey.bHasValue ? tKey.nValue : 8);
}

struct Node_140C1D300
{
    Node_140C1D300* pNext;                  // 0x00
    Key_140C1D300 tKey;                     // 0x08
    unsigned long long nValue;              // 0x20
};

struct Map_140C1D300
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C1D300** ppBuckets;             // 0x08
};

struct Service_140C1D300
{
    char unk0x00[0x2F018];
    Map_140C1D300 tMap;                     // 0x2F018
};

static __forceinline Node_140C1D300* Find_140C1D300(Map_140C1D300* pMap, const Key_140C1D300& tKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    for (Node_140C1D300* pNode = pMap->ppBuckets[HashKey_140C1D300(tKey) & (pMap->nBucketCount - 1)]; pNode; pNode = pNode->pNext)
        if (pNode->tKey == tKey)
            return pNode;
    return nullptr;
}

static __forceinline unsigned long long& At_140C1D300(Map_140C1D300* pMap, const Key_140C1D300& tKey)
{
    Node_140C1D300* pNode = pMap->ppBuckets[HashKey_140C1D300(tKey) & (pMap->nBucketCount - 1)];
    while (!(pNode->tKey == tKey))
        pNode = pNode->pNext;
    return pNode->nValue;
}

// 0x0000000140C1D300
unsigned long long sub_0000000140C1D300(Service_140C1D300* pService, const Key_140C1D300* pKey)
{
    if (!Find_140C1D300(&pService->tMap, *pKey))
        return 0;
    return At_140C1D300(&pService->tMap, *pKey);
}
