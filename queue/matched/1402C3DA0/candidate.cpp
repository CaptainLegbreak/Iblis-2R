// Looks the 64-bit key up in the global hash map and returns a pointer to its value, or null.
struct Node_1402C3DA0
{
    Node_1402C3DA0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    char aValue[1];                             // 0x10
};

struct Map_1402C3DA0
{
    unsigned long long nBuckets;                // 0x00
    Node_1402C3DA0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1402C3DA0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1402C3DA0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1402C3DA0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern void* g_0000000141DEC968;   // 0x0000000141DEC968

// 0x00000001402C3DA0
void* sub_00000001402C3DA0(unsigned long long nKey)
{
    Map_1402C3DA0* pMap = (Map_1402C3DA0*)g_0000000141DEC968;
    if (!pMap)
        return 0;
    Node_1402C3DA0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return pNode->aValue;
}
