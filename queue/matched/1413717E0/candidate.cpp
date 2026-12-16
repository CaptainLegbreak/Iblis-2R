struct Node_1413717E0
{
    Node_1413717E0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    void* pValue;                               // 0x10
};

struct Map_1413717E0
{
    char unk0x00[0x18];
    unsigned long long nBuckets;                // 0x18
    Node_1413717E0** pBuckets;                  // 0x20

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1413717E0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1413717E0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1413717E0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the 64-bit key up in the hash map and returns its value, or null when the key is not there.
// 0x00000001413717E0
void* sub_00000001413717E0(const Map_1413717E0* pMap, unsigned long long nKey)
{
    const Node_1413717E0* pNode = pMap->Find(nKey);
    return pNode ? pNode->pValue : 0;
}
