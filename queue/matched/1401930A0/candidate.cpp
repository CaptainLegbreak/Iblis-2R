struct Node_1401930A0
{
    Node_1401930A0* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    int nValue;                     // 0x0C
};

struct Node;
extern Node** g_00000001419EB810;   // 0x00000001419EB810
extern unsigned long long g_00000001419EB808;   // 0x00000001419EB808

inline unsigned long long Mix_1401930A0(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Map_14019B180
{
    int& sub_000000014019B180(const unsigned int& nKeyRef);   // 0x000000014019B180
};

// Looks nKey up in the global hash table and, when it is there, returns the value kept for it; -1 otherwise.
// 0x00000001401930A0
int sub_00000001401930A0(unsigned int nKey)
{
    Node_1401930A0** aBuckets = (*(Node_1401930A0***)&g_00000001419EB810);
    if (!aBuckets)
        return -1;

    Node_1401930A0** ppNode = &aBuckets[Mix_1401930A0(nKey) & (g_00000001419EB808 - 1)];
    for (Node_1401930A0* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppNode = &pNode->pNext;

    return *ppNode ? *(&((Map_14019B180*)(&g_00000001419EB808))->sub_000000014019B180(*(const unsigned int*)(&nKey))) : -1;
}
