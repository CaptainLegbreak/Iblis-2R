// 0x00000001410661B0  walks the owner's hash map at +0x28 and erases every entry whose value has its flag at
// +0xF0 set.

struct Node_1412CD290
{
    Node_1412CD290* pNext;           // 0x00
    char aKey[8];                    // 0x08
    char aValue[8];                  // 0x10: the value 0x1410662E0 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412CD290
{
    Node_1412CD290* pNode;
    Node_1412CD290** ppBucket;
    Node_1412CD290** ppEnd;

    Iterator_1412CD290& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

struct HashMap_1412CD290
{
    unsigned long long nBuckets;     // 0x00
    Node_1412CD290** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1412CD290 End()
    {
        Iterator_1412CD290 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1412CD290 Begin()
    {
        Iterator_1412CD290 tIt;
        tIt.pNode = *ppBuckets;
        tIt.ppBucket = ppBuckets;
        tIt.ppEnd = ppBuckets + nBuckets;
        if (!tIt.pNode)
        {
            for (++tIt.ppBucket; tIt.ppBucket < tIt.ppEnd; ++tIt.ppBucket)
            {
                tIt.pNode = *tIt.ppBucket;
                if (tIt.pNode)
                    break;
            }
        }
        return tIt;
    }
    Iterator_1412CD290 sub_00000001410663F0(Iterator_1412CD290 tWhere);   // 0x00000001410663F0
};

struct MapValue_1410661B0
{
    char pad00[0xF0];
    bool bRemove;                    // 0xF0
};

struct Owner_1410661B0
{
    char pad00[0x28];
    HashMap_1412CD290 tMap;          // 0x28

    void sub_00000001410661B0();
};

// 0x00000001410661B0
void Owner_1410661B0::sub_00000001410661B0()
{
    if (!tMap.ppBuckets)
        return;
    Iterator_1412CD290 tIt = tMap.Begin();
    while (tIt.pNode)
    {
        if ((*(MapValue_1410661B0**)tIt.pNode->aValue)->bRemove)
            tIt = tMap.sub_00000001410663F0(tIt);
        else
            ++tIt;
    }
}
