// The key of the item class registered for the advanced stash that has nClass in its inner set, or 0: walks the outer hash
// map (bucket array 0x1418FAFB0, bucket count 0x1418FAFA8) and looks nClass up in each entry's own map.
struct Node_14007A5A0
{
    Node_14007A5A0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    char aValue[8];                             // 0x10
};

struct Map_14007A5A0
{
    unsigned long long nBuckets;                // 0x00
    Node_14007A5A0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14007A5A0* Find(unsigned int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14007A5A0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14007A5A0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }

    bool Contains(unsigned int nKey) const
    {
        if (!pBuckets)
            return false;
        for (Node_14007A5A0* pNode = pBuckets[Hash(nKey) & (nBuckets - 1)]; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                return true;
        }
        return false;
    }
};

struct Registration_14013E820
{
    Registration_14013E820* pNext;              // 0x00
    unsigned char nKey;                         // 0x08
    Map_14007A5A0 tClasses;                     // 0x10
};

struct BlzHashTable;
extern BlzHashTable g_00000001418FAFA8;   // 0x00000001418FAFA8
extern Registration_14013E820** g_00000001418FAFB0;   // 0x00000001418FAFB0
// iblis: differs the same nodes, with the key as this unit reads it

struct Iterator_14013E820
{
    Registration_14013E820** ppBucket;
    Registration_14013E820** ppEnd;
    Registration_14013E820* pNode;

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        SkipEmpty();
    }
};

// 0x000000014013E820
unsigned char sub_000000014013E820(unsigned int nClass)
{
    if (!g_00000001418FAFB0)
        return false;
    Iterator_14013E820 it;
    it.ppBucket = g_00000001418FAFB0;
    it.ppEnd = g_00000001418FAFB0 + *reinterpret_cast<unsigned long long*>(&g_00000001418FAFA8);
    it.pNode = *it.ppBucket;
    if (!it.pNode)
    {
        while (++it.ppBucket < it.ppEnd)
        {
            it.pNode = *it.ppBucket;
            if (it.pNode)
                break;
        }
    }
    for (Iterator_14013E820 tNext = it; tNext.pNode; tNext.Next())
    {
        if (tNext.pNode->tClasses.Contains(nClass))
            return tNext.pNode->nKey;
    }
    return 0;
}
