struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0
int sub_000000014118F2C0(void*); // 0x14118F2C0

struct Message_141201440
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
    unsigned long long nValue;              // 0x28
};
extern Message_141201440* g_0000000141E0FF48;   // 0x0000000141E0FF48

// Computes the serialized size (two optional sub-messages, falling back to the default instance's, then an optional
// varint, then unknown fields) and caches it at +0x14.
// 0x000000014121EAF0
int sub_000000014121EAF0(Message_141201440* pThis)
{
    int nSize = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nSize = 1 + sub_000000014118F2C0(pThis->pFirst ? pThis->pFirst : g_0000000141E0FF48->pFirst);
        if (pThis->nHasBits & 2)
            nSize += 1 + sub_000000014118F2C0(pThis->pSecond ? pThis->pSecond : g_0000000141E0FF48->pSecond);
        if (pThis->nHasBits & 4)
            nSize += 1 + VarintSize64(pThis->nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
