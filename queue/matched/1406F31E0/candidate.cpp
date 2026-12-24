struct Box_1406F31E0
{
    char pad00[0x20];
    void* pOwner;                           // 0x20
    char pad28[0x40 - 0x28];
};

struct BoxList_1406F31E0
{
    Box_1406F31E0* pData;                   // 0x00
    int nCount;                             // 0x08
    char pad0C[0x1C];
};

struct Pair_1406F31E0
{
    int nFirst;                             // 0x00: list in the low two bits, index above them
    int nSecond;                            // 0x04
};

struct Boxes_1406F31E0
{
    char pad00[0x10];
    Pair_1406F31E0* pPairs;                 // 0x10
    char pad18[0x1C - 0x18];
    int nPairCount;                         // 0x1C
    char pad20[0x30 - 0x20];
    BoxList_1406F31E0 aLists[4];            // 0x30
};

struct Sink_1406F31E0;

void sub_0000000140714270(Boxes_1406F31E0* pBoxes);   // 0x0000000140714270
void sub_00000001406FCAA0(Sink_1406F31E0* pSink, void* pFirst, void* pSecond);   // 0x00000001406FCAA0

// The owner of the box an id names, or null for a bad id.
static __forceinline void* GetOwner_1406F31E0(Boxes_1406F31E0* pBoxes, int nList, int nIndex)
{
    const BoxList_1406F31E0* pList = &pBoxes->aLists[nList];
    if (nIndex >= 0 && pList->nCount > nIndex)
        return pList->pData[nIndex].pOwner;
    return nullptr;
}

// Collects the overlapping pairs, then reports each distinct pair's owners to the sink once.
// 0x00000001406F31E0
void sub_00000001406F31E0(Boxes_1406F31E0* pBoxes, Sink_1406F31E0* pSink)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        sub_0000000140714270(pBoxes);
        long long nCount = pBoxes->nPairCount;
        if (nCount <= 0)
            return;
        long long i = 0;
        for (;;)
        {
            const Pair_1406F31E0* pPair = &pBoxes->pPairs[i];
            const int nIndexB = pPair->nSecond >> 2;
            const int nIndexA = pPair->nFirst >> 2;
            const int nListA = pPair->nFirst & 3;
            const int nListB = pPair->nSecond & 3;
            void* pFirst = GetOwner_1406F31E0(pBoxes, nListA, nIndexA);
            void* pSecond = GetOwner_1406F31E0(pBoxes, nListB, nIndexB);
            sub_00000001406FCAA0(pSink, pFirst, pSecond);
            ++i;
            while (i < nCount && pBoxes->pPairs[i].nFirst == pPair->nFirst && pBoxes->pPairs[i].nSecond == pPair->nSecond)
                ++i;
            if (i >= nCount)
                return;
        }
    }();
}
