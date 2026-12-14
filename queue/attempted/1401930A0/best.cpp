struct Node_1401930A0
{
    Node_1401930A0* pNext;
    int nKey;                               // 0x08
};
struct Map_1401930A0
{
    int* Lookup(const int* pKey);   // 0x000000014019B180
};
extern Node_1401930A0** g_00000001419EB810;   // 0x00000001419EB810
extern unsigned long long g_00000001419EB808;   // 0x00000001419EB808
extern Map_1401930A0 g_00000001419EB800;   // 0x00000001419EB800

inline unsigned long long Hash_1401930A0(unsigned int nKey)
{
    unsigned long long n = nKey * 0xFF51AFD7ED558CCDull;
    n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return n ^ (n >> 33);
}

// Looks the key up in the table; gives the mapped value or -1 when the key is not there.
// 0x00000001401930A0
int sub_00000001401930A0(int nKey)
{
    if (g_00000001419EB810)
    {
        Node_1401930A0** ppSlot = &g_00000001419EB810[Hash_1401930A0(nKey) & (g_00000001419EB808 - 1)];
        Node_1401930A0* pNode = *ppSlot;
        while (pNode && pNode->nKey != nKey)
        {
            ppSlot = &pNode->pNext;
            pNode = pNode->pNext;
        }
        if (*ppSlot)
            return *g_00000001419EB800.Lookup(&nKey);
    }
    return -1;
}
