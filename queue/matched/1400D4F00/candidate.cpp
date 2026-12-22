// iblis: std:c++17
struct Node_1400D4F00
{
    Node_1400D4F00* pNext;                      // 0x00
    int nKey;                                   // 0x08
};
struct Set_1400D4F00
{
    unsigned long long nBuckets;                // 0x00
    Node_1400D4F00** pBuckets;                  // 0x08
    char unk0x10[0x1B8];
    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    Node_1400D4F00* Find(int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400D4F00** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400D4F00* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
// Whether the indexed hash set holds the key.
// 0x00000001400D4F00
bool sub_00000001400D4F00(const Set_1400D4F00* pSets, unsigned int nIndex, int nKey)
{
    return pSets[nIndex].Find(nKey) != 0;
}
