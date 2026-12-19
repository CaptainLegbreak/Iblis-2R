struct Unknown_14072D8E0 { void* p0; void* p8; };
struct Bytes_14072D8E0 { void* pData; unsigned int nSize; };
struct Message_14072D8E0
{
    void* pVtbl;                       // 0x00
    Unknown_14072D8E0* pUnknown;       // 0x08
    unsigned int nHasBits;             // 0x10
    int nCachedSize;                   // 0x14
    unsigned long long nValue;         // 0x18
    Bytes_14072D8E0* pBytes;           // 0x20
};
unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0
int UnknownFieldsSize(Unknown_14072D8E0** ppUnknown);   // 0x0000000140A6CFB0
inline int VarintSize32_14072D8E0(unsigned int n){ if(n<(1u<<7))return 1; if(n<(1u<<14))return 2; if(n<(1u<<21))return 3; if(n<(1u<<28))return 4; return 5; }

// Computes the message size (a varint field and a bytes field plus unknown fields) and caches it at +0x14.
// 0x000000014072D8E0
int sub_000000014072D8E0(Message_14072D8E0* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (nBits & 0xffu)
    {
        if (nBits & 1)
            nSize = static_cast<int>(VarintSize64(pThis->nValue)) + 1;
        if (nBits & 2)
            nSize += 1 + VarintSize32_14072D8E0(pThis->pBytes->nSize) + pThis->pBytes->nSize;
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
