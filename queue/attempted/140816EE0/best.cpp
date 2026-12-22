void sub_00000001408088E0(unsigned int* pState);   // 0x00000001408088E0

struct Random_140816EE0
{
    unsigned int* pState;       // 0x00: 624 words
    unsigned int nIndex;        // 0x08
};

struct IntSpan_140816EE0
{
    int* pData;                 // 0x00
    unsigned int nCount;        // 0x08
};

// Fills the span with random integers in [nMin, nMax]: takes state words four-aligned, regenerating the 624-word
// state when it runs out, and reduces each word modulo the range.
// 0x0000000140816EE0
void sub_0000000140816EE0(Random_140816EE0* pThis, IntSpan_140816EE0* pOut, int nMin, int nMax)
{
    unsigned int nLeft = pOut->nCount;
    int* pDest = pOut->pData;
    unsigned int nIndex = pThis->nIndex;
    if (nLeft)
    {
        unsigned int nRange = nMax - nMin + 1;
        do
        {
            nIndex = (nIndex + 3) & ~3u;
            int nAvailable = 0x270 - nIndex;
            if (nAvailable <= 0)
            {
                sub_00000001408088E0(pThis->pState);
                nIndex = 0;
                nAvailable = 0x270;
            }
            unsigned int nTake = nLeft < (unsigned int)nAvailable ? nLeft : nAvailable;
            nLeft -= nTake;
            unsigned int* pWord = pThis->pState + nIndex;
            nIndex += nTake;
            for (unsigned int* pEnd = pWord + nTake; pWord < pEnd; ++pWord)
                *pDest++ = *pWord % nRange + nMin;
        } while (nLeft);
    }
    pThis->nIndex = nIndex;
}
