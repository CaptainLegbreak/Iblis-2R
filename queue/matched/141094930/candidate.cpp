struct Node_0000000141094930
{
    Node_0000000141094930* pNext;   // 0x00
    unsigned long long nKey;        // 0x08
    void* pValue;                   // 0x10
};

struct HashMap_0000000141094930
{
    unsigned long long nBuckets;               // 0x00  a power of two
    Node_0000000141094930** ppBuckets;         // 0x08
};

inline unsigned long long Mix(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}

// Looks a key up in a chained hash map keyed by a 64-bit value; returns the stored value, or null.
// 0x0000000141094930
void* sub_0000000141094930(HashMap_0000000141094930* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    Node_0000000141094930** ppLink = &pMap->ppBuckets[Mix(nKey) & (pMap->nBuckets - 1)];
    for (Node_0000000141094930* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_0000000141094930* pFound = *ppLink;
    return pFound ? pFound->pValue : nullptr;
}
