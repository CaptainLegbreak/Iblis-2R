extern "C" void* memset(void* pDest, int n0000000140FD8A50alue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140F54780
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140F54780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Convert(const Span_140F54780* pSrc, Span_140F54780* pDst);
};

struct Format_140F54780
{
    virtual void Slot0();
    virtual Converter_140F54780* GetConverter();
};

// Converts pSrc into pDst through the format's converter; clears pDst (at least 8 bytes) when there is none or it fails.
// 0x0000000140F54780
void sub_0000000140F54780(Span_140F54780* pDst, Format_140F54780* pFormat, const Span_140F54780* pSrc)
{
    Converter_140F54780* pConverter = pFormat->GetConverter();
    unsigned int nCount = pDst->nCount;
    if (pConverter)
    {
        Span_140F54780 tDst = { pDst->pData, nCount, pDst->nStride };
        Span_140F54780 tSrc = { pSrc->pData, nCount, pSrc->nStride };
        if (pConverter->Convert(&tSrc, &tDst))
            return;
    }
    unsigned int nBytes = nCount * pDst->nStride;
    memset(pDst->pData, 0, nBytes > 8 ? nBytes : 8);
}
