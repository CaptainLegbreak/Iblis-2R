extern "C" void* memset(void* pDest, int n0000000140FD8430alue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140F54160
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140F54160
{
    virtual void Slot0();
    virtual bool Convert(const Span_140F54160* pSrc, Span_140F54160* pDst);
};

struct Format_140F54160
{
    virtual void Slot0();
    virtual Converter_140F54160* GetConverter();
};

// Converts pSrc into pDst through the format's converter; clears pDst (at least 4 bytes) when there is none or it fails.
// 0x0000000140F54160
void sub_0000000140F54160(Span_140F54160* pDst, Format_140F54160* pFormat, const Span_140F54160* pSrc)
{
    Converter_140F54160* pConverter = pFormat->GetConverter();
    unsigned int nCount = pDst->nCount;
    if (pConverter)
    {
        Span_140F54160 tDst = { pDst->pData, nCount, pDst->nStride };
        Span_140F54160 tSrc = { pSrc->pData, nCount, pSrc->nStride };
        if (pConverter->Convert(&tSrc, &tDst))
            return;
    }
    unsigned int nBytes = nCount * pDst->nStride;
    memset(pDst->pData, 0, nBytes > 4 ? nBytes : 4);
}
