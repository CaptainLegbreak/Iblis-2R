struct sub_140F1D510_Span
{
    unsigned char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// 0x0000000140F1D510
void sub_0000000140F1D510(void* pThis, sub_140F1D510_Span* pSpan)
{
    unsigned int nStride = pSpan->nStride;
    unsigned char* p = pSpan->pData;
    unsigned char* pEnd = p + nStride * pSpan->nCount;
    while (p < pEnd)
    {
        *(unsigned int*)p = 0x7FFF7FFF;
        p += nStride;
        *(unsigned int*)p = 0x7FFF7FFF;
        p += nStride;
        *(unsigned int*)p = 0;
        p += nStride;
        *(unsigned int*)p = 0;
        p += nStride;
        *(unsigned int*)p = 0x7FFF;
        p += nStride;
        *(unsigned int*)p = 0x7FFF0000;
        p += nStride;
    }
}
