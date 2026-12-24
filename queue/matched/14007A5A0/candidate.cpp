struct Node_14007A5A0
{
    Node_14007A5A0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    char aValue[8];                             // 0x10
};

struct Head_14151F380
{
    unsigned long long nBuckets;                // 0x00
    Node_14007A5A0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14007A5A0* Find(unsigned int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14007A5A0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14007A5A0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

Head_14151F380* sub_000000014007A390();   // 0x000000014007A390

// Looks up nKey in the map that sub_14007A390 returns and gives the value stored with it, or null.
// 0x000000014007A5A0
void* sub_000000014007A5A0(unsigned int nKey)
{
    Node_14007A5A0* pNode = sub_000000014007A390()->Find(nKey);
    if (!pNode)
        return nullptr;
    return pNode->aValue;
}
