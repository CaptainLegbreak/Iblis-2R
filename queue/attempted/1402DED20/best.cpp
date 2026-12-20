struct Node_1402DED20
{
    Node_1402DED20* pNext;                      // 0x00
    int nKey;                                   // 0x08
};

struct Map_1402DED20
{
    unsigned long long nBuckets;                // 0x00
    Node_1402DED20** pBuckets;                  // 0x08

    __forceinline static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    __forceinline bool Contains(int nKey) const
    {
        if (!pBuckets)
            return false;
        Node_1402DED20** ppSlot = &pBuckets[Hash((unsigned int)nKey) & (nBuckets - 1)];
        for (Node_1402DED20* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot != 0;
    }
};

struct Unlocks_1402DED20
{
    Map_1402DED20 tMap00;                       // 0x00
    unsigned char aPad10[0x10];                 // 0x10
    Map_1402DED20 tMap20;                       // 0x20
    unsigned char aPad30[0x10];                 // 0x30
    Map_1402DED20 tMap40;                       // 0x40
};

struct Item_1402DED20
{
    unsigned char aPad00[0x46];
    unsigned short nId;                         // 0x46
};

struct Entry_1402DED20
{
    short* pKey;                                // 0x00
    long long nIndex;                           // 0x08
};

extern unsigned long long g_0000000141D70688;   // 0x0000000141D70688
extern unsigned long long g_0000000141D70690;   // 0x0000000141D70690
extern unsigned long long g_0000000141D70698;   // 0x0000000141D70698
extern short** g_0000000141E154F0;              // 0x0000000141E154F0
extern unsigned long long g_0000000141E154F8;   // 0x0000000141E154F8
extern Entry_1402DED20* g_0000000141E15508;     // 0x0000000141E15508
extern unsigned long long g_0000000141E15510;   // 0x0000000141E15510
extern Item_1402DED20** g_0000000141E15520;     // 0x0000000141E15520
extern unsigned long long g_0000000141E15528;   // 0x0000000141E15528

__forceinline float Ratio_1402DED20(unsigned long long nHave, unsigned long long nTotal)
{
    float fOne = 1.0f;
    float fRatio = (float)nHave / (float)nTotal;
    if (0.0f > fRatio)
        return 0.0f;
    return fRatio > fOne ? fOne : fRatio;
}

// Fraction of one kind of collection unlocked (0 to 1): kind 0 counts entries in the third map, kind 1 items in
// the map at 0x40, kind 2 keys in the map at 0x20.
// 0x00000001402DED20
float sub_00000001402DED20(const Unlocks_1402DED20* pUnlocks, unsigned char nKind)
{
    if (nKind == 0)
    {
        unsigned long long nTotal = g_0000000141D70698;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (Entry_1402DED20* p = g_0000000141E15508; p != g_0000000141E15508 + g_0000000141E15510; ++p)
        {
            if (p->nIndex != 1 && pUnlocks->tMap00.Contains(*p->pKey))
                ++nHave;
        }
        return Ratio_1402DED20(nHave, g_0000000141D70698);
    }
    if (nKind == 1)
    {
        unsigned long long nTotal = g_0000000141D70688;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (short** p = g_0000000141E154F0; p != g_0000000141E154F0 + g_0000000141E154F8; ++p)
        {
            if (pUnlocks->tMap20.Contains(**p))
                ++nHave;
        }
        return Ratio_1402DED20(nHave, nTotal);
    }
    if (nKind == 2)
    {
        unsigned long long nTotal = g_0000000141D70690;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (Item_1402DED20** p = g_0000000141E15520; p != g_0000000141E15520 + g_0000000141E15528; ++p)
        {
            if (pUnlocks->tMap40.Contains((*p)->nId))
                ++nHave;
        }
        return Ratio_1402DED20(nHave, nTotal);
    }
    return 0.0f;
}
