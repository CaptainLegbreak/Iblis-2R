struct Node_14015C270
{
    Node_14015C270* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    int nValue;                     // 0x0C
};

struct Node;
extern Node** g_00000001418FC7A0;   // 0x00000001418FC7A0
extern unsigned long long g_00000001418FC798;   // 0x00000001418FC798

inline unsigned long long Mix_14015C270(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Map_14015FEA0
{
    int& sub_000000014015FEA0(const unsigned int& nKeyRef);   // 0x000000014015FEA0
};

// Looks nKey up in the global hash table and, when it is there, returns the value kept for it; -1 otherwise.
// 0x000000014015C270
int sub_000000014015C270(unsigned int nKey)
{
    Node_14015C270** aBuckets = (*(Node_14015C270***)&g_00000001418FC7A0);
    if (!aBuckets)
        return -1;

    Node_14015C270** ppNode = &aBuckets[Mix_14015C270(nKey) & (g_00000001418FC798 - 1)];
    for (Node_14015C270* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppNode = &pNode->pNext;

    return *ppNode ? *(&((Map_14015FEA0*)(&g_00000001418FC798))->sub_000000014015FEA0(*(const unsigned int*)(&nKey))) : -1;
}
