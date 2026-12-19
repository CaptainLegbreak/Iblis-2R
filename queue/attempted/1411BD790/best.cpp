struct Unknown_1411BD790 { void* p0; void* p8; };
struct Bytes_1411BD790 { void* pData; unsigned int nSize; };
struct Message_1411BD790
{
    void* pVtbl;                       // 0x00
    Unknown_1411BD790* pUnknown;       // 0x08
    unsigned int nHasBits;             // 0x10
    int nCachedSize;                   // 0x14
    Bytes_1411BD790* pBytes;           // 0x18
    unsigned long long nValue;         // 0x20
};
unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0
int UnknownFieldsSize(Unknown_1411BD790** ppUnknown);   // 0x0000000140A6CFB0
inline int VarintSize32_1411BD790(unsigned int n){ if(n<(1u<<7))return 1; if(n<(1u<<14))return 2; if(n<(1u<<21))return 3; if(n<(1u<<28))return 4; return 5; }

// Computes the message size (a bytes field and a varint field plus unknown fields) and caches it at +0x14.
// 0x00000001411BD790
int sub_00000001411BD790(Message_1411BD790* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (nBits & 0xffu)
    {
        if (nBits & 1)
            nSize = 1 + VarintSize32_1411BD790(pThis->pBytes->nSize) + pThis->pBytes->nSize;
        if (nBits & 2)
            nSize += static_cast<int>(VarintSize64(pThis->nValue)) + 1;
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
