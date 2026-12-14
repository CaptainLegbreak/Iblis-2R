// Looks the 64-bit key up in the global hash map and returns a pointer to its value, or null.
struct Node_14030CBC0
{
    Node_14030CBC0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    char aValue[1];                             // 0x10
};

struct Map_14030CBC0
{
    unsigned long long nBuckets;                // 0x00
    Node_14030CBC0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14030CBC0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14030CBC0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14030CBC0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern void* g_0000000141EDBBD0;   // 0x0000000141EDBBD0

// 0x000000014030CBC0
void* sub_000000014030CBC0(unsigned long long nKey)
{
    Map_14030CBC0* pMap = (Map_14030CBC0*)g_0000000141EDBBD0;
    if (!pMap)
        return 0;
    Node_14030CBC0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return pNode->aValue;
}
