struct Node_14106FCA0
{
    Node_14106FCA0* pNext;   // 0x00
    char aPad08[0x18];   // 0x08
    unsigned long long nKeyA;   // 0x20
    unsigned long long nKeyB;   // 0x28
};

struct Key_14106FCA0
{
    char aPad00[0x18];   // 0x00
    unsigned long long nKeyA;   // 0x18
    unsigned long long nKeyB;   // 0x20
};

struct Iterator_14106FCA0
{
    Node_14106FCA0* pNode;   // 0x00
    Node_14106FCA0** pBucket;   // 0x08
    Node_14106FCA0** pEnd;   // 0x10
};

static inline unsigned long long Mix_14106FCA0(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

static inline void HashCombine_14106FCA0(unsigned long long& nSeed, unsigned long long nValue)
{
    nSeed ^= Mix_14106FCA0(nValue) + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2);
}

struct Map_14106FCA0
{
    unsigned long long nBuckets;   // 0x00
    Node_14106FCA0** pBuckets;   // 0x08

    static Node_14106FCA0** FindPrevious(Node_14106FCA0** ppSlot, const Key_14106FCA0& tKey)
    {
        for (Node_14106FCA0* pNode = *ppSlot; pNode; pNode = pNode->pNext)
        {
            if (tKey.nKeyA == pNode->nKeyA && tKey.nKeyB == pNode->nKeyB)
                return ppSlot;
            ppSlot = &pNode->pNext;
        }
        return 0;
    }

    Iterator_14106FCA0 Find(const Key_14106FCA0& tKey) const;
};

// Finds the node whose two keys equal tKey's, as an iterator over the bucket array.
// 0x000000014106FCA0
Iterator_14106FCA0 Map_14106FCA0::Find(const Key_14106FCA0& tKey) const
{
    Iterator_14106FCA0 tResult;
    if (!pBuckets)
    {
        tResult.pBucket = pBuckets + nBuckets;
        tResult.pEnd = pBuckets + nBuckets;
        tResult.pNode = 0;
        return tResult;
    }
    unsigned long long nSeed = 0;
    HashCombine_14106FCA0(nSeed, tKey.nKeyA);
    HashCombine_14106FCA0(nSeed, tKey.nKeyB);
    unsigned long long nIndex = nSeed & (nBuckets - 1);
    Node_14106FCA0** ppPrev = FindPrevious(&pBuckets[nIndex], tKey);
    Node_14106FCA0* pFound = ppPrev ? *ppPrev : 0;
    tResult.pNode = pFound;
    tResult.pEnd = pBuckets + nBuckets;
    tResult.pBucket = pBuckets + (pFound ? nIndex : nBuckets);
    return tResult;
}
