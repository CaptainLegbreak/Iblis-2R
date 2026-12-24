void sub_00000001407A5E80(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001407A5E80
void sub_00000001407977C0(unsigned int* pState);   // 0x00000001407977C0

// A strided array of floats.
struct FloatView_140797670
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A packed copy of the view for the contiguous fill.
struct Span_140797670
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

// A Mersenne twister: 624 words of state.
struct Random_140797670
{
    char unk0x00[0x18];
    unsigned int* pState;                   // 0x18
    unsigned int nIndex;                    // 0x20

    unsigned int Next()
    {
        unsigned int* p;
        unsigned int nNext;
        if (nIndex < 624)
        {
            p = &pState[nIndex];
            nNext = nIndex + 1;
        }
        else
        {
            sub_00000001407977C0(pState);
            p = pState;
            nNext = 1;
        }
        nIndex = nNext;
        return *p;
    }
};

// Fills the view with random floats in [0, 1): through 0x1407A5E80 when the floats are packed, one at a time otherwise.
// 0x0000000140797670
void sub_0000000140797670(Random_140797670* pRandom, const FloatView_140797670* pView, void* p3, void* p4)
{
    if (pView->nStride == 4)
    {
        Span_140797670 tSpan = { pView->pData, pView->nCount };
        sub_00000001407A5E80((char*)pRandom + 24, &tSpan, pRandom, p4);
        return;
    }
    for (unsigned int i = 0; i < pView->nCount; ++i)
    {
        unsigned int nBits = (pRandom->Next() & 0x7FFFFF) | 0x3F800000;
        *(float*)(pView->pData + i * pView->nStride) = *(float*)&nBits - 1.0f;
    }
}
