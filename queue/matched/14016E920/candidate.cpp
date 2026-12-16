struct Inner_14016E920
{
    int nValue;                                      // +0x00
};

struct Value_14016E920
{
    char _unk0x00[0x10];
    Inner_14016E920* pInner;                         // +0x10
};

struct Node_14016E920
{
    Node_14016E920* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_14016E920* pValue;                         // +0x10
};

struct HashMap_14016E920
{
    unsigned long long nBuckets;                     // +0x00
    Node_14016E920** ppBuckets;                      // +0x08
};

// Looks the key up in a chained hash map (64-bit mix hash) and returns the value's inner int, or 0.
// 0x000000014016E920
int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_14016E920** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_14016E920* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }

    if (!*ppLink)
        return 0;
    return (*ppLink)->pValue->pInner->nValue;
}
