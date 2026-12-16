struct Node_1407D7C40
{
    Node_1407D7C40* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    void* pValue;                               // 0x10
};

struct Map_1407D7C40
{
    unsigned long long nBuckets;                // 0x00
    Node_1407D7C40** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1407D7C40* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1407D7C40** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1407D7C40* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

int sub_00000001407D8370(void* pValue, void* pArg, void* pArg3, void* pArg4);   // 0x00000001407D8370
extern Map_1407D7C40 g_0000000141D0B258;   // 0x0000000141D0B258

// 0x00000001407D7C40
int sub_00000001407D7C40(unsigned long long nKey, void* pArg, void* pArg3, void* pArg4)
{
    Node_1407D7C40* pNode = g_0000000141D0B258.Find(nKey);
    if (!pNode)
        return 2;
    return sub_00000001407D8370(pNode->pValue, pArg, pArg3, pArg4);
}
