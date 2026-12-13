struct sub_140F1D440_Span
{
    unsigned char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// 0x0000000140F1D440
void sub_0000000140F1D440(void* pThis, sub_140F1D440_Span* pSpan)
{
    unsigned int nStride = pSpan->nStride;
    unsigned char* p = pSpan->pData;
    unsigned char* pEnd = p + nStride * pSpan->nCount;
    while (p < pEnd)
    {
        *(unsigned int*)p = 0xFFFFFFFF;
        p += nStride;
        *(unsigned int*)p = 0xFFFFFFFF;
        p += nStride;
        *(unsigned int*)p = 0;
        p += nStride;
        *(unsigned int*)p = 0;
        p += nStride;
        *(unsigned int*)p = 0xFFFF;
        p += nStride;
        *(unsigned int*)p = 0xFFFF0000;
        p += nStride;
    }
}
