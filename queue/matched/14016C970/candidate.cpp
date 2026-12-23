// Whether any item class registered for the advanced stash has nClass in its inner set: walks the outer hash map
// (bucket array 0x1419EA020, bucket count 0x1419EA018) and looks nClass up in each entry's own map.
struct Node_1400893F0
{
    Node_1400893F0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    char aValue[8];                             // 0x10
};

struct Map_1400893F0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400893F0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400893F0* Find(unsigned int nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400893F0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400893F0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }

    bool Contains(unsigned int nKey) const
    {
        if (!pBuckets)
            return false;
        for (Node_1400893F0* pNode = pBuckets[Hash(nKey) & (nBuckets - 1)]; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                return true;
        }
        return false;
    }
};

struct Registration_14016C970
{
    Registration_14016C970* pNext;              // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    Map_1400893F0 tClasses;                     // 0x10
};

struct BlzHashTable;
extern BlzHashTable g_00000001419EA018;   // 0x00000001419EA018
extern Registration_14016C970** g_00000001419EA020;   // 0x00000001419EA020

struct Iterator_14016C970
{
    Registration_14016C970** ppBucket;
    Registration_14016C970** ppEnd;
    Registration_14016C970* pNode;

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

// 0x000000014016C970
bool UI_HasAdvancedStashRegistrationForItemClass(unsigned int nClass)
{
    if (!g_00000001419EA020)
        return false;
    Iterator_14016C970 it;
    it.ppBucket = g_00000001419EA020;
    it.ppEnd = g_00000001419EA020 + *reinterpret_cast<unsigned long long*>(&g_00000001419EA018);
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
    for (Iterator_14016C970 tNext = it; tNext.pNode; tNext.Next())
    {
        if (tNext.pNode->tClasses.Contains(nClass))
            return true;
    }
    return false;
}
