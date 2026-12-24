struct Node_14029BBD0;

struct Iterator_14029BBD0
{
    Node_14029BBD0* pNode;                  // 0x00
    Node_14029BBD0** ppBucket;              // 0x08
    Node_14029BBD0** ppEnd;                 // 0x10

    __forceinline Iterator_14029BBD0() {}
    Iterator_14029BBD0(Node_14029BBD0* pStart, Node_14029BBD0** ppStart, Node_14029BBD0** ppLast)
        : pNode(pStart), ppBucket(ppStart), ppEnd(ppLast)
    {
    }

    __forceinline Iterator_14029BBD0(Node_14029BBD0** ppStart, Node_14029BBD0** ppLast)
        : pNode(*ppStart), ppBucket(ppStart), ppEnd(ppLast)
    {
        if (!pNode)
            Next();
    }

    __forceinline void Next()
    {
        ++ppBucket;
        while (ppBucket < ppEnd)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
            ++ppBucket;
        }
    }
};

struct HashMap_14029BBD0
{
    unsigned long long nBuckets;            // 0x00
    Node_14029BBD0** ppBuckets;             // 0x08
    unsigned long long unk0x10;
    unsigned long long unk0x18;

    Iterator_14029BBD0 sub_000000014029D880(Iterator_14029BBD0 tFirst, Iterator_14029BBD0 tLast);   // 0x000000014029D880

    __forceinline Iterator_14029BBD0 Begin()
    {
        Iterator_14029BBD0 tResult;
        if (!ppBuckets)
            tResult = End();
        else
            tResult = Iterator_14029BBD0(ppBuckets, ppBuckets + nBuckets);
        return tResult;
    }

    __forceinline Iterator_14029BBD0 End()
    {
        return Iterator_14029BBD0(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }

    __forceinline void Clear()
    {
        Iterator_14029BBD0 tEnd = End();
        Iterator_14029BBD0 tBegin;
        if (ppBuckets)
            tBegin = Iterator_14029BBD0(ppBuckets, ppBuckets + nBuckets);
        else
            tBegin = End();
        sub_000000014029D880(tBegin, tEnd);
    }
};

struct Caches_14029BBD0
{
    HashMap_14029BBD0 tFirst;               // 0x00
    HashMap_14029BBD0 tSecond;              // 0x20
    HashMap_14029BBD0 tThird;               // 0x40
};

// Empties one of the three maps (0 to 2), or all of them for 3.
// 0x000000014029BBD0
void sub_000000014029BBD0(Caches_14029BBD0* pThis, unsigned char nWhich)
{
    if (nWhich == 3 || nWhich == 0)
        pThis->tFirst.Clear();
    if (nWhich == 3 || nWhich == 1)
        pThis->tSecond.Clear();
    if (nWhich == 3 || nWhich == 2)
        pThis->tThird.Clear();
}
