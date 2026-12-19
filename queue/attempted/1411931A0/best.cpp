struct Unknown_1411931A0 { void* p0; void* p8; };
struct Message_1411931A0
{
    void* pVtbl;                       // 0x00
    Unknown_1411931A0* pUnknown;       // 0x08
    unsigned int nHasBits;             // 0x10
    int nCachedSize;                   // 0x14
    float f18;                         // 0x18
    float f1C;                         // 0x1C
    unsigned int nValue;               // 0x20
};
int UnknownFieldsSize(Unknown_1411931A0** ppUnknown);   // 0x0000000140A6CFB0

inline int VarintSize32_1411931A0(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

// Protobuf ByteSizeLong: two fixed32 fields and one uint32 varint, plus unknown fields; caches the size.
// 0x00000001411931A0
int sub_00000001411931A0(Message_1411931A0* pThis)
{
    int nSize = 0;
    const unsigned int nBits = pThis->nHasBits;
    if (nBits & 0xffu)
    {
        if (nBits & 1)
            nSize += 5;
        if (nBits & 2)
            nSize += 5;
        if (nBits & 4)
            nSize += 1 + VarintSize32_1411931A0(pThis->nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
