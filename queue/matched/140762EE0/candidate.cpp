struct Box_140762EE0
{
    char pad00[0x20];
    void* pOwner;                           // 0x20
    char pad28[0x40 - 0x28];
};

struct BoxList_140762EE0
{
    Box_140762EE0* pData;                   // 0x00
    int nCount;                             // 0x08
    char pad0C[0x1C];
};

struct Pair_140762EE0
{
    int nFirst;                             // 0x00: list in the low two bits, index above them
    int nSecond;                            // 0x04
};

struct Boxes_140762EE0
{
    char pad00[0x10];
    Pair_140762EE0* pPairs;                 // 0x10
    char pad18[0x1C - 0x18];
    int nPairCount;                         // 0x1C
    char pad20[0x30 - 0x20];
    BoxList_140762EE0 aLists[4];            // 0x30
};

struct Sink_140762EE0;

void sub_00000001407819C0(Boxes_140762EE0* pBoxes);   // 0x00000001407819C0
void sub_000000014076C7A0(Sink_140762EE0* pSink, void* pFirst, void* pSecond);   // 0x000000014076C7A0

// The owner of the box an id names, or null for a bad id.
static __forceinline void* GetOwner_140762EE0(Boxes_140762EE0* pBoxes, int nList, int nIndex)
{
    const BoxList_140762EE0* pList = &pBoxes->aLists[nList];
    if (nIndex >= 0 && pList->nCount > nIndex)
        return pList->pData[nIndex].pOwner;
    return nullptr;
}

// Collects the overlapping pairs, then reports each distinct pair's owners to the sink once.
// 0x0000000140762EE0
void sub_0000000140762EE0(Boxes_140762EE0* pBoxes, Sink_140762EE0* pSink)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        sub_00000001407819C0(pBoxes);
        long long nCount = pBoxes->nPairCount;
        if (nCount <= 0)
            return;
        long long i = 0;
        for (;;)
        {
            const Pair_140762EE0* pPair = &pBoxes->pPairs[i];
            const int nIndexB = pPair->nSecond >> 2;
            const int nIndexA = pPair->nFirst >> 2;
            const int nListA = pPair->nFirst & 3;
            const int nListB = pPair->nSecond & 3;
            void* pFirst = GetOwner_140762EE0(pBoxes, nListA, nIndexA);
            void* pSecond = GetOwner_140762EE0(pBoxes, nListB, nIndexB);
            sub_000000014076C7A0(pSink, pFirst, pSecond);
            ++i;
            while (i < nCount && pBoxes->pPairs[i].nFirst == pPair->nFirst && pBoxes->pPairs[i].nSecond == pPair->nSecond)
                ++i;
            if (i >= nCount)
                return;
        }
    }();
}
