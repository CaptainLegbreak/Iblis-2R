extern "C" void* memset(void* pDest, int nValue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140F55110
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140F55110;
struct ConverterVtbl_140F55110
{
    void* pfnSlots[7];
    bool (*pfnClear)(Converter_140F55110* pThis, Span_140F55110* pSpan);   // 0x38
};
struct Converter_140F55110
{
    ConverterVtbl_140F55110* pVtbl;         // 0x00
};

inline bool Clear(Converter_140F55110* p, Span_140F55110 t) { bool (*pfn)(Converter_140F55110*, Span_140F55110*) = p->pVtbl->pfnClear; return pfn(p, &t); }
struct Format_140F55110
{
    virtual void Slot0();
    virtual Converter_140F55110* GetConverter();
};

// Clears a span through the format's converter, or with zeros (at least 4 bytes) when there is none or it fails.
// 0x0000000140F55110
void sub_0000000140F55110(Span_140F55110* pSpan, Format_140F55110* pFormat)
{
    Converter_140F55110* pConverter = pFormat->GetConverter();
    const unsigned int nCount = pSpan->nCount;
    if (pConverter)
    {
        if (Clear(pConverter, { pSpan->pData, nCount, pSpan->nStride }))
            return;
    }
    struct { unsigned int v; } tBytes = {nCount * pSpan->nStride};
    const unsigned int& nBytes = tBytes.v;
    memset(pSpan->pData, 0, nBytes > 4 ? nBytes : 4);
}
