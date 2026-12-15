extern "C" void* memset(void* pDest, int n0000000140FD8430alue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140FD8430
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140FD8430
{
    virtual void Slot0();
    virtual bool Convert(const Span_140FD8430* pSrc, Span_140FD8430* pDst);
};

struct Format_140FD8430
{
    virtual void Slot0();
    virtual Converter_140FD8430* GetConverter();
};

// Converts pSrc into pDst through the format's converter; clears pDst (at least 4 bytes) when there is none or it fails.
// 0x0000000140FD8430
void sub_0000000140FD8430(Span_140FD8430* pDst, Format_140FD8430* pFormat, const Span_140FD8430* pSrc)
{
    Converter_140FD8430* pConverter = pFormat->GetConverter();
    unsigned int nCount = pDst->nCount;
    if (pConverter)
    {
        Span_140FD8430 tDst = { pDst->pData, nCount, pDst->nStride };
        Span_140FD8430 tSrc = { pSrc->pData, nCount, pSrc->nStride };
        if (pConverter->Convert(&tSrc, &tDst))
            return;
    }
    unsigned int nBytes = nCount * pDst->nStride;
    memset(pDst->pData, 0, nBytes > 4 ? nBytes : 4);
}
