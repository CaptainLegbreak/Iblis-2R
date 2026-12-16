struct Node_14136EFB0
{
    Node_14136EFB0* pNext;                      // 0x00
    unsigned long long nKey;                          // 0x08
};

struct Set_14136EFB0
{
    char unk0x00[0x68];
    unsigned long long nBuckets;                // 0x68
    Node_14136EFB0** pBuckets;                  // 0x80

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14136EFB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14136EFB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14136EFB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set (64-bit keys) holds the key.
// 0x000000014136EFB0
bool sub_000000014136EFB0(const Set_14136EFB0* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}
