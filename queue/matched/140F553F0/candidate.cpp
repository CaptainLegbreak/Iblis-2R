extern "C" void* memset(void* pDest, int n0000000140FD96C0alue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140F553F0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140F553F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Convert(const Span_140F553F0* pSrc, Span_140F553F0* pDst);
};

struct Format_140F553F0
{
    virtual void Slot0();
    virtual Converter_140F553F0* GetConverter();
};

// Converts pSrc into pDst through the format's converter; clears pDst (at least 4 bytes) when there is none or it fails.
// 0x0000000140F553F0
void sub_0000000140F553F0(Span_140F553F0* pDst, Format_140F553F0* pFormat, const Span_140F553F0* pSrc)
{
    Converter_140F553F0* pConverter = pFormat->GetConverter();
    unsigned int nCount = pDst->nCount;
    if (pConverter)
    {
        Span_140F553F0 tDst = { pDst->pData, nCount, pDst->nStride };
        Span_140F553F0 tSrc = { pSrc->pData, nCount, pSrc->nStride };
        if (pConverter->Convert(&tSrc, &tDst))
            return;
    }
    unsigned int nBytes = nCount * pDst->nStride;
    memset(pDst->pData, 0, nBytes > 4 ? nBytes : 4);
}
