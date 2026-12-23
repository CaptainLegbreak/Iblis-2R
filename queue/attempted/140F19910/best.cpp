// Culler for kind 2, view 1: maps a range of the frame's item list through the
// visible-index maps and hands each chunk to the distance culler.
struct RadixItem_140F19910
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};

struct MapEntry_140F19910
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    int nStride;                            // 0x0c
};

struct Array_140F19910
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    int nStride;                            // 0x0c
};

struct Span_140F19910
{
    void* pData;                            // 0x00
    int nEnd;                               // 0x08
    int nStride;                            // 0x0c
};

struct OutSpan_140F19910
{
    RadixItem_140F19910* pItems;            // 0x00
    int nCount;                             // 0x08
};

struct Sorter_140F19910
{
    char aUnknown00[0x2c];
    int nField2C;                           // 0x2c
    char aUnknown30[4];
    float aBase[3];                         // 0x34
    Array_140F19910 tCull;                  // 0x40
    char aUnknown50[0x10];
    Array_140F19910 tMap;                   // 0x60
    Array_140F19910 tGroup;                 // 0x70
    char aUnknown80[0x40];
    float* pFloats;                         // 0xc0
};

void sub_0000000140F1A670(OutSpan_140F19910* pOut, const Span_140F19910* pCull, const float* pBase,
                          const Span_140F19910* pMap, const float* pFloats, int nField2C);   // 0x0000000140F1A670

// 0x0000000140F19910
void sub_0000000140F19910(Sorter_140F19910* pSorter, unsigned int nFirst, unsigned int nCount,
                          const OutSpan_140F19910& tItems)
{
    const Array_140F19910& tGroup = pSorter->tGroup;
    unsigned int i = 0;
    unsigned int nTotal = 0;
    i = 0;
    while (i < pSorter->tGroup.nCount)
    {
        unsigned int nNext = nTotal + *(const unsigned int*)((const char*)pSorter->tGroup.pData + i * pSorter->tGroup.nStride);
        if (nNext > nFirst)
            break;
        nTotal = nNext;
        ++i;
    }

    unsigned int nStart;
    unsigned int nSkip;
    if (i == tGroup.nCount)
    {
        nStart = 0;
        nSkip = 0;
    }
    else
    {
        nSkip = nFirst - nTotal;
        nStart = 0;
        if (nTotal < nFirst)
        {
            const MapEntry_140F19910* pEntry = (const MapEntry_140F19910*)((const char*)pSorter->tMap.pData + i * pSorter->tMap.nStride);
            if (!pEntry->pData || !pEntry->nCount ||
                *(const unsigned int*)((const char*)pSorter->tGroup.pData + i * pSorter->tGroup.nStride) == pEntry->nCount)
            {
                nStart = nSkip;
            }
            else if (nSkip)
            {
                int nStride = pEntry->nStride;
                const char* pMap = (const char*)pEntry->pData;
                unsigned int nRemain = nSkip;
                do
                {
                    unsigned int nIndex = nStart++;
                    if (pMap[nStride * nIndex])
                        --nRemain;
                } while (nRemain);
            }
        }
    }

    unsigned int j = 0;
    unsigned int nTotal2 = 0;
    const unsigned int nTarget = nFirst + nCount;
    j = 0;
    while (j < pSorter->tGroup.nCount)
    {
        unsigned int nNext = nTotal2 + *(const unsigned int*)((const char*)pSorter->tGroup.pData + j * pSorter->tGroup.nStride);
        if (nNext > nTarget)
            break;
        nTotal2 = nNext;
        ++j;
    }

    unsigned int nEnd;
    if (j == tGroup.nCount)
    {
        nEnd = 0;
    }
    else
    {
        nEnd = 0;
        if (nTotal2 < nTarget)
        {
            const MapEntry_140F19910* pEntry = (const MapEntry_140F19910*)((const char*)pSorter->tMap.pData + j * pSorter->tMap.nStride);
            unsigned int nRemain = nTarget - nTotal2;
            if (!pEntry->pData || !pEntry->nCount ||
                *(const unsigned int*)((const char*)pSorter->tGroup.pData + j * pSorter->tGroup.nStride) == pEntry->nCount)
            {
                nEnd = nRemain;
            }
            else if (nRemain)
            {
                int nStride = pEntry->nStride;
                const char* pMap = (const char*)pEntry->pData;
                do
                {
                    unsigned int nIndex = nEnd++;
                    if (pMap[nStride * nIndex])
                        --nRemain;
                } while (nRemain);
            }
        }
    }

    unsigned int nOffset = 0;
    while (nOffset < nCount)
    {
        const MapEntry_140F19910* pCullEntry = (const MapEntry_140F19910*)((const char*)pSorter->tCull.pData + i * pSorter->tCull.nStride);
        unsigned int nLen = *(const unsigned int*)((const char*)pSorter->tGroup.pData + i * pSorter->tGroup.nStride);
        unsigned int nLeft = nLen - nSkip;
        unsigned int nChunk = nCount - nOffset;
        if (nLeft + nOffset <= nCount)
            nChunk = nLeft;

        unsigned int nSpanEnd;
        if (i == j)
            nSpanEnd = nEnd;
        else
            nSpanEnd = pCullEntry->nCount;
        nSpanEnd -= nStart;

        float* pFloats = pSorter->pFloats + (nFirst + nOffset);

        const MapEntry_140F19910* pMapEntry = (const MapEntry_140F19910*)((const char*)pSorter->tMap.pData + i * pSorter->tMap.nStride);
        Span_140F19910 tSpanC;
        if (pMapEntry->pData && pMapEntry->nCount)
        {
            tSpanC.pData = (char*)pMapEntry->pData + nStart * pMapEntry->nStride;
            tSpanC.nEnd = nSpanEnd;
            tSpanC.nStride = pMapEntry->nStride;
        }
        else
        {
            tSpanC.pData = 0;
            tSpanC.nEnd = 0;
            tSpanC.nStride = 0;
        }

        Span_140F19910 tSpanA;
        tSpanA.pData = (char*)pCullEntry->pData + nStart * pCullEntry->nStride;
        tSpanA.nEnd = nSpanEnd;
        tSpanA.nStride = pCullEntry->nStride;

        OutSpan_140F19910 tOut;
        tOut.pItems = &tItems.pItems[nOffset];
        tOut.nCount = nChunk;

        sub_0000000140F1A670(&tOut, &tSpanA, pSorter->aBase, &tSpanC, pFloats, pSorter->nField2C);

        nOffset += nChunk;
        ++i;
        nStart = 0;
        nSkip = 0;
    }
}
