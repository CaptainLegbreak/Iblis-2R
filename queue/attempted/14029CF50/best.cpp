struct Node_14029CF50
{
    Node_14029CF50* pNext;                      // 0x00
    int nKey;                                   // 0x08
};

struct Map_14029CF50
{
    unsigned long long nBuckets;                // 0x00
    Node_14029CF50** pBuckets;                  // 0x08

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
        Node_14029CF50** ppSlot = &pBuckets[Hash((unsigned int)nKey) & (nBuckets - 1)];
        for (Node_14029CF50* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot != 0;
    }
};

struct Unlocks_14029CF50
{
    Map_14029CF50 tMap00;                       // 0x00
    unsigned char aPad10[0x10];                 // 0x10
    Map_14029CF50 tMap20;                       // 0x20
    unsigned char aPad30[0x10];                 // 0x30
    Map_14029CF50 tMap40;                       // 0x40
};

struct Item_14029CF50
{
    unsigned char aPad00[0x46];
    unsigned short nId;                         // 0x46
};

struct Entry_14029CF50
{
    short* pKey;                                // 0x00
    long long nIndex;                           // 0x08
};

extern unsigned long long g_0000000141C81478;   // 0x0000000141C81478
extern unsigned long long g_0000000141C81488;   // 0x0000000141C81488
extern unsigned long long g_0000000141C81480;   // 0x0000000141C81480
extern short** g_0000000141D26270;              // 0x0000000141D26270
extern unsigned long long g_0000000141D26278;   // 0x0000000141D26278
extern Entry_14029CF50* g_0000000141D26288;     // 0x0000000141D26288
extern unsigned long long g_0000000141D26290;   // 0x0000000141D26290
extern Item_14029CF50** g_0000000141D262A0;     // 0x0000000141D262A0
extern unsigned long long g_0000000141D262A8;   // 0x0000000141D262A8

__forceinline float Ratio_14029CF50(unsigned long long nHave, unsigned long long nTotal)
{
    float fOne = 1.0f;
    float fRatio = (float)nHave / (float)nTotal;
    if (0.0f > fRatio)
        return 0.0f;
    return fRatio > fOne ? fOne : fRatio;
}

// Fraction of one kind of collection unlocked (0 to 1): kind 0 counts entries in the third map, kind 1 items in
// the map at 0x40, kind 2 keys in the map at 0x20.
// 0x000000014029CF50
float sub_000000014029CF50(const Unlocks_14029CF50* pUnlocks, unsigned char nKind)
{
    if (nKind == 0)
    {
        unsigned long long nTotal = g_0000000141C81480;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (Entry_14029CF50* p = g_0000000141D26288; p != g_0000000141D26288 + g_0000000141D26290; ++p)
        {
            if (p->nIndex != 1 && pUnlocks->tMap00.Contains(*p->pKey))
                ++nHave;
        }
        return Ratio_14029CF50(nHave, g_0000000141C81480);
    }
    if (nKind == 1)
    {
        unsigned long long nTotal = g_0000000141C81478;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (short** p = g_0000000141D26270; p != g_0000000141D26270 + g_0000000141D26278; ++p)
        {
            if (pUnlocks->tMap20.Contains(**p))
                ++nHave;
        }
        return Ratio_14029CF50(nHave, nTotal);
    }
    if (nKind == 2)
    {
        unsigned long long nTotal = g_0000000141C81488;
        if (!nTotal)
            return 0.0f;
        unsigned long long nHave = 0;
        for (Item_14029CF50** p = g_0000000141D262A0; p != g_0000000141D262A0 + g_0000000141D262A8; ++p)
        {
            if (pUnlocks->tMap40.Contains((*p)->nId))
                ++nHave;
        }
        return Ratio_14029CF50(nHave, nTotal);
    }
    return 0.0f;
}
