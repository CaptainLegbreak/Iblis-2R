void sub_00000001408088E0(unsigned int* pState);   // 0x00000001408088E0

// A 624-entry generator state (Mersenne-style, as 0x140808430 reads it) and the next index into it.
struct Random_140816DF0
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                    // 0x08
};

struct Span_140816DF0
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08
};

// Fills the span with raw state words, four at a time from a four-aligned index, regenerating the state when used up.
// 0x0000000140816DF0
void sub_0000000140816DF0(Random_140816DF0* pRandom, Span_140816DF0* pSpan)
{
    unsigned int nLeft = pSpan->nCount;
    unsigned int* pOut = pSpan->pData;
    unsigned int nIndex = pRandom->nIndex;
    while (nLeft)
    {
        nIndex = (nIndex + 3) & ~3u;
        int nAvailable = 0x270 - nIndex;
        if (nAvailable <= 0)
        {
            sub_00000001408088E0(pRandom->pState);
            nIndex = 0;
            nAvailable = 0x270;
        }
        unsigned int nTake = nLeft < (unsigned int)nAvailable ? nLeft : (unsigned int)nAvailable;
        const unsigned int* p = pRandom->pState + nIndex;
        const unsigned int* pEnd = p + nTake;
        for (; p <= pEnd - 4; p += 4, pOut += 4)
        {
            pOut[0] = p[0]; pOut[1] = p[1]; pOut[2] = p[2]; pOut[3] = p[3];
        }
        for (; p < pEnd; ++p)
            *pOut++ = *p;
        nLeft -= nTake;
        nIndex += nTake;
    }
    pRandom->nIndex = nIndex;
}
