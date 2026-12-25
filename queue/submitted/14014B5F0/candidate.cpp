struct Flag_14014B5F0
{
    char unk0x00[0x10];
    int* pValue;                      // 0x10
};

struct Node_14014B5F0
{
    Node_14014B5F0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_14014B5F0* pEntry;                     // 0x10
};

struct Map_14014B5F0
{
    unsigned long long nBuckets;                // 0x00
    Node_14014B5F0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14014B5F0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14014B5F0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14014B5F0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

// The number kept under a key, or 0 when there is none.
inline int GetInt_14014B5F0(const Map_14014B5F0* pMap, unsigned long long nKey)
{
    Node_14014B5F0* pNode = pMap->Find(nKey);
    return pNode ? *pNode->pEntry->pValue : 0;
}

// Whether panel 11 is open and the number under its key is 3.
// 0x000000014014B5F0
int sub_000000014014B5F0()
{
    const int nState = GetInt_14014B5F0(static_cast<const Map_14014B5F0*>(g_0000000141E076B0), 0x838E27F92C679132ull);
    if (!g_0000000141DDF000[11])
        return 0;
    if (nState != 3)
        return 0;
    return 1;

}
