struct Random_140808850
{
    void* p00;                              // 0x00
    unsigned int* pState;                   // 0x08
    unsigned int nIndex;                    // 0x10
};

struct Span_140808850
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct PackedSpan_140808850
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};

void sub_00000001408088E0(unsigned int* pState);   // 0x00000001408088E0
void sub_0000000140816DF0(char* pThis, PackedSpan_140808850* pSpan);   // 0x0000000140816DF0
// iblis: differs the bulk fill reads only the generator and a packed {data, count} span; the tree's extra two arguments are whatever r8/r9 hold

// Fills a strided span of dwords with raw generator words; a packed span goes to the bulk fill.
// 0x0000000140808850
void sub_0000000140808850(Random_140808850* pRandom, Span_140808850* pSpan)
{
    if (pSpan->nStride == 4)
    {
        PackedSpan_140808850 tPacked;
        tPacked.pData = pSpan->pData;
        tPacked.nCount = pSpan->nCount;
        sub_0000000140816DF0((char*)pRandom + 8, &tPacked);
        return;
    }
    for (unsigned int i = 0; i < pSpan->nCount; ++i)
    {
        unsigned int nIndex = pRandom->nIndex;
        unsigned int* pValue;
        unsigned int nNext;
        if (nIndex < 0x270)
        {
            nNext = nIndex + 1;
            pValue = &pRandom->pState[nIndex];
        }
        else
        {
            sub_00000001408088E0(pRandom->pState);
            pValue = pRandom->pState;
            nNext = 1;
        }
        unsigned int nValue = *pValue;
        pRandom->nIndex = nNext;
        *(unsigned int*)(pSpan->pData + i * pSpan->nStride) = nValue;
    }
}
