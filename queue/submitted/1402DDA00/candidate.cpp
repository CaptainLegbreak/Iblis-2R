struct Node_1402DDA00;

struct Iterator_1402DDA00
{
    Node_1402DDA00* pNode;                  // 0x00
    Node_1402DDA00** ppBucket;              // 0x08
    Node_1402DDA00** ppEnd;                 // 0x10

    __forceinline Iterator_1402DDA00() {}
    Iterator_1402DDA00(Node_1402DDA00* pStart, Node_1402DDA00** ppStart, Node_1402DDA00** ppLast)
        : pNode(pStart), ppBucket(ppStart), ppEnd(ppLast)
    {
    }

    __forceinline Iterator_1402DDA00(Node_1402DDA00** ppStart, Node_1402DDA00** ppLast)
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

struct HashMap_1402DDA00
{
    unsigned long long nBuckets;            // 0x00
    Node_1402DDA00** ppBuckets;             // 0x08
    unsigned long long unk0x10;
    unsigned long long unk0x18;

    Iterator_1402DDA00 sub_00000001402DF650(Iterator_1402DDA00 tFirst, Iterator_1402DDA00 tLast);   // 0x00000001402DF650

    __forceinline Iterator_1402DDA00 Begin()
    {
        Iterator_1402DDA00 tResult;
        if (!ppBuckets)
            tResult = End();
        else
            tResult = Iterator_1402DDA00(ppBuckets, ppBuckets + nBuckets);
        return tResult;
    }

    __forceinline Iterator_1402DDA00 End()
    {
        return Iterator_1402DDA00(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }

    __forceinline void Clear()
    {
        Iterator_1402DDA00 tEnd = End();
        Iterator_1402DDA00 tBegin;
        if (ppBuckets)
            tBegin = Iterator_1402DDA00(ppBuckets, ppBuckets + nBuckets);
        else
            tBegin = End();
        sub_00000001402DF650(tBegin, tEnd);
    }
};

struct Caches_1402DDA00
{
    HashMap_1402DDA00 tFirst;               // 0x00
    HashMap_1402DDA00 tSecond;              // 0x20
    HashMap_1402DDA00 tThird;               // 0x40
};

// Empties one of the three maps (0 to 2), or all of them for 3.
// 0x00000001402DDA00
void sub_00000001402DDA00(Caches_1402DDA00* pThis, unsigned char nWhich)
{
    if (nWhich == 3 || nWhich == 0)
        pThis->tFirst.Clear();
    if (nWhich == 3 || nWhich == 1)
        pThis->tSecond.Clear();
    if (nWhich == 3 || nWhich == 2)
        pThis->tThird.Clear();
}
