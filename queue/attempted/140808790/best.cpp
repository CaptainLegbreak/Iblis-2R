void sub_0000000140816FA0(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140816FA0
void sub_00000001408088E0(unsigned int* pState);   // 0x00000001408088E0

// A strided array of floats.
struct FloatView_140808790
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A packed copy of the view for the contiguous fill.
struct Span_140808790
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

// A Mersenne twister: 624 words of state.
struct Random_140808790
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
            sub_00000001408088E0(pState);
            p = pState;
            nNext = 1;
        }
        nIndex = nNext;
        return *p;
    }
};

// Fills the view with random floats in [0, 1): through 0x140816FA0 when the floats are packed, one at a time otherwise.
// 0x0000000140808790
void sub_0000000140808790(Random_140808790* pRandom, const FloatView_140808790* pView, void* p3, void* p4)
{
    if (pView->nStride == 4)
    {
        Span_140808790 tSpan = { pView->pData, pView->nCount };
        sub_0000000140816FA0((char*)pRandom + 24, &tSpan, pRandom, p4);
        return;
    }
    for (unsigned int i = 0; i < pView->nCount; ++i)
    {
        unsigned int nBits = (pRandom->Next() & 0x7FFFFF) | 0x3F800000;
        *(float*)(pView->pData + i * pView->nStride) = *(float*)&nBits - 1.0f;
    }
}
