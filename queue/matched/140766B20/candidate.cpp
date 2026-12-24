struct Node_140766B20
{
    Node_140766B20* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    void* pValue;                               // 0x10
};

struct Map_140766B20
{
    unsigned long long nBuckets;                // 0x00
    Node_140766B20** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140766B20* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140766B20** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140766B20* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

int sub_0000000140767250(void* pValue, void* pArg, void* pArg3, void* pArg4);   // 0x0000000140767250
extern Map_140766B20 g_0000000141C1C038;   // 0x0000000141C1C038

// 0x0000000140766B20
int sub_0000000140766B20(unsigned long long nKey, void* pArg, void* pArg3, void* pArg4)
{
    Node_140766B20* pNode = g_0000000141C1C038.Find(nKey);
    if (!pNode)
        return 2;
    return sub_0000000140767250(pNode->pValue, pArg, pArg3, pArg4);
}
