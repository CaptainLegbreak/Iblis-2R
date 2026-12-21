using U64 = unsigned long long;

struct Node_14113AB60
{
    Node_14113AB60* pNext;
    unsigned int nKey;
};

struct Iterator_14113AB60
{
    Node_14113AB60* pNode;
    Node_14113AB60** ppBucket;
    Node_14113AB60** ppEnd;
};

inline U64 Hash_14113AB60(U64 h)
{
    h = (h ^ (h >> 33)) * 0xff51afd7ed558ccdull;
    h = (h ^ (h >> 33)) * 0xc4ceb9fe1a85ec53ull;
    return h ^ (h >> 33);
}

inline Node_14113AB60** Find_14113AB60(Node_14113AB60** ppLink, unsigned int nKey)
{
    while (Node_14113AB60* pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

struct Table_14113AB60
{
    U64 nBucketCount;
    Node_14113AB60** ppBuckets;

    Iterator_14113AB60 Find(const unsigned int& nKey);
};

// Looks a key up in an integer-keyed hash table and returns an iterator to its node, or the end iterator.
// 0x000000014113AB60
Iterator_14113AB60 Table_14113AB60::Find(const unsigned int& nKey)
{
    Iterator_14113AB60 tResult;
    Node_14113AB60** ppTable = ppBuckets;
    if (!ppTable)
    {
        tResult.pNode = nullptr;
        tResult.ppBucket = ppTable + nBucketCount;
        tResult.ppEnd = ppTable + nBucketCount;
        return tResult;
    }
    unsigned int nValue = nKey;
    U64 nIndex = Hash_14113AB60(nValue) & (nBucketCount - 1);
    Node_14113AB60* pNode = *Find_14113AB60(&ppBuckets[nIndex], nValue);
    tResult.pNode = pNode;
    tResult.ppEnd = ppBuckets + nBucketCount;
    tResult.ppBucket = ppBuckets + (!pNode ? nBucketCount : nIndex);
    return tResult;
}
