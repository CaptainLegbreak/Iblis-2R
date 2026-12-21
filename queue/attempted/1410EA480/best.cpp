// 0x00000001410EA480  walks the owner's hash map at +0x28 and erases every entry whose value has its flag at
// +0xF0 set.

struct Node_1413585E0
{
    Node_1413585E0* pNext;           // 0x00
    char aKey[8];                    // 0x08
    char aValue[8];                  // 0x10: the value 0x1410EA5B0 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413585E0
{
    Node_1413585E0* pNode;
    Node_1413585E0** ppBucket;
    Node_1413585E0** ppEnd;

    Iterator_1413585E0& operator++()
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

struct HashMap_1413585E0
{
    unsigned long long nBuckets;     // 0x00
    Node_1413585E0** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1413585E0 End()
    {
        Iterator_1413585E0 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1413585E0 Begin()
    {
        Iterator_1413585E0 tIt;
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
    Iterator_1413585E0 sub_00000001410EA6C0(Iterator_1413585E0 tWhere);   // 0x00000001410EA6C0
};

struct MapValue_1410EA480
{
    char pad00[0xF0];
    bool bRemove;                    // 0xF0
};

struct Owner_1410EA480
{
    char pad00[0x28];
    HashMap_1413585E0 tMap;          // 0x28

    void sub_00000001410EA480();
};

// 0x00000001410EA480
void Owner_1410EA480::sub_00000001410EA480()
{
    if (!tMap.ppBuckets)
        return;
    Iterator_1413585E0 tIt = tMap.Begin();
    while (tIt.pNode)
    {
        if ((*(MapValue_1410EA480**)tIt.pNode->aValue)->bRemove)
            tIt = tMap.sub_00000001410EA6C0(tIt);
        else
            ++tIt;
    }
}
