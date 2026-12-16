struct Node_140650500
{
    Node_140650500* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    int nValue;                     // 0x0C
};

extern Node_140650500** g_0000000141A865E0;   // 0x0000000141A865E0
extern unsigned long long g_0000000141A865D8;   // 0x0000000141A865D8

inline unsigned long long Mix_140650500(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Looks nKey up in the global hash table; -1 when the table is missing or the key is not there.
// 0x0000000140650500
int sub_0000000140650500(unsigned int nKey)
{
    Node_140650500** aBuckets = g_0000000141A865E0;
    if (!aBuckets)
        return -1;

    Node_140650500** ppNode = &aBuckets[Mix_140650500(nKey) & (g_0000000141A865D8 - 1)];
    for (Node_140650500* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppNode = &pNode->pNext;

    Node_140650500* pNode = *ppNode;
    return pNode ? pNode->nValue : -1;
}
