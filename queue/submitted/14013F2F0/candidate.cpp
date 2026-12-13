struct Node_14013F2F0
{
    Node_14013F2F0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
};

struct Set_14013F2F0
{
    char unk0x00[0x78];
    unsigned long long nBuckets;                // 0x78
    Node_14013F2F0** pBuckets;                  // 0x80

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14013F2F0* Find(unsigned int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14013F2F0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14013F2F0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set holds the key.
// 0x000000014013F2F0
bool sub_000000014013F2F0(const Set_14013F2F0* pSet, unsigned int nKey)
{
    return pSet->Find(nKey) != 0;
}
