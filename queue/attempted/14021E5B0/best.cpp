struct Point_14021E5B0
{
    int nX;
    int nY;
};

struct Object_14021E5B0
{
    char pad000[0x5DC];
    int nExtraX;        // 0x5DC
    int nExtraY;        // 0x5E0
    int nOffsetX;       // 0x5E4
    int nOffsetY;       // 0x5E8
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

namespace
{
// The verified lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400A3BB0
__declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}
void sub_00000001401F3DB0(Object_14021E5B0* pThis, Point_14021E5B0* pPoint);   // 0x00000001401F3DB0

// Converts the point by the object's offset, plus the extra offset when the flag is set.
// 0x000000014021E5B0
Point_14021E5B0* sub_000000014021E5B0(Object_14021E5B0* pThis, Point_14021E5B0* pPoint)
{
    sub_00000001401F3DB0(pThis, pPoint);
    Point_14021E5B0 tResult;
    tResult.nX = pPoint->nX + pThis->nOffsetX;
    tResult.nY = pThis->nOffsetY + pPoint->nY;
    if (sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918), 0xF2D7CF8E9CC08212ull))
    {
        tResult.nX += pThis->nExtraX;
        tResult.nY += pThis->nExtraY;
    }
    *pPoint = tResult;
    return pPoint;
}
