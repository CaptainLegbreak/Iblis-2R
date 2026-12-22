extern "C" void* memset(void* pDest, int nValue, size_t nSize);

// A strided span: element i is at pData + i * nStride.
struct Span_140FD93E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Converter_140FD93E0;
struct ConverterVtbl_140FD93E0
{
    void* pfnSlots[7];
    bool (*pfnClear)(Converter_140FD93E0* pThis, Span_140FD93E0* pSpan);   // 0x38
};
struct Converter_140FD93E0
{
    ConverterVtbl_140FD93E0* pVtbl;         // 0x00
};

inline bool Clear(Converter_140FD93E0* p, Span_140FD93E0 t) { bool (*pfn)(Converter_140FD93E0*, Span_140FD93E0*) = p->pVtbl->pfnClear; return pfn(p, &t); }
struct Format_140FD93E0
{
    virtual void Slot0();
    virtual Converter_140FD93E0* GetConverter();
};

// Clears a span through the format's converter, or with zeros (at least 4 bytes) when there is none or it fails.
// 0x0000000140FD93E0
void sub_0000000140FD93E0(Span_140FD93E0* pSpan, Format_140FD93E0* pFormat)
{
    Converter_140FD93E0* pConverter = pFormat->GetConverter();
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
