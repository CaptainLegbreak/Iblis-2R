struct Node_1400893F0
{
    Node_1400893F0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    char aValue[8];                             // 0x10
};

struct Head_1415ADA70
{
    unsigned long long nBuckets;                // 0x00
    Node_1400893F0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400893F0* Find(unsigned int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400893F0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400893F0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

Head_1415ADA70* sub_00000001400891E0();   // 0x00000001400891E0

// Looks up nKey in the map that sub_1400891E0 returns and gives the value stored with it, or null.
// 0x00000001400893F0
void* sub_00000001400893F0(unsigned int nKey)
{
    Node_1400893F0* pNode = sub_00000001400891E0()->Find(nKey);
    if (!pNode)
        return nullptr;
    return pNode->aValue;
}
