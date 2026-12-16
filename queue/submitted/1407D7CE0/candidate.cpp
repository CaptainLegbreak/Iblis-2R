struct Node_1407D7CE0
{
    Node_1407D7CE0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    void* pValue;                               // 0x10
};

struct Map_1407D7CE0
{
    unsigned long long nBuckets;                // 0x00
    Node_1407D7CE0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1407D7CE0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1407D7CE0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1407D7CE0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

int sub_00000001407D8900(void* pValue, void* pArg, bool bFlag);   // 0x00000001407D8900
extern Map_1407D7CE0 g_0000000141D0B258;   // 0x0000000141D0B258

// 0x00000001407D7CE0
int sub_00000001407D7CE0(unsigned long long nKey, void* pArg)
{
    Node_1407D7CE0* pNode = g_0000000141D0B258.Find(nKey);
    if (!pNode)
        return 2;
    return sub_00000001407D8900(pNode->pValue, pArg, false);
}
