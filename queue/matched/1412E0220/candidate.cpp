struct Node_1412E0220
{
    Node_1412E0220* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    void* pValue;                               // 0x10
};

struct Map_1412E0220
{
    char unk0x00[0x68];
    unsigned long long nBuckets;                // 0x68
    Node_1412E0220** pBuckets;                  // 0x70

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1412E0220* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1412E0220** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1412E0220* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the 64-bit key up in the hash map and returns its value, or null when the key is not there.
// 0x00000001412E0220
void* sub_00000001412E0220(const Map_1412E0220* pMap, unsigned long long nKey)
{
    const Node_1412E0220* pNode = pMap->Find(nKey);
    return pNode ? pNode->pValue : 0;
}
