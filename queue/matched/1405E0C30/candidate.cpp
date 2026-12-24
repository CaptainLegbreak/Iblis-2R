struct Node_1405E0C30
{
    Node_1405E0C30* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    int nValue;                     // 0x0C
};

extern Node_1405E0C30** g_0000000141997408;   // 0x0000000141997408
extern unsigned long long g_0000000141997400;   // 0x0000000141997400

inline unsigned long long Mix_1405E0C30(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Looks nKey up in the global hash table; -1 when the table is missing or the key is not there.
// 0x00000001405E0C30
int sub_00000001405E0C30(unsigned int nKey)
{
    Node_1405E0C30** aBuckets = g_0000000141997408;
    if (!aBuckets)
        return -1;

    Node_1405E0C30** ppNode = &aBuckets[Mix_1405E0C30(nKey) & (g_0000000141997400 - 1)];
    for (Node_1405E0C30* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppNode = &pNode->pNext;

    Node_1405E0C30* pNode = *ppNode;
    return pNode ? pNode->nValue : -1;
}
