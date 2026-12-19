struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Message_14124F460
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue;              // 0x18
};

unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0
int UnknownFieldsSize(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

inline int VarintSize32_14124F460(unsigned int nValue)
{
    if (nValue < (1u << 7))
        return 1;
    if (nValue < (1u << 14))
        return 2;
    if (nValue < (1u << 21))
        return 3;
    if (nValue < (1u << 28))
        return 4;
    return 5;
}

// Computes the message size (one varint field plus unknown fields), caches it at +0x14 and
// returns it with its own length prefix.
// 0x000000014124F460
int sub_000000014124F460(Message_14124F460* pThis)
{
    int nSize = 0;
    if (static_cast<unsigned char>(pThis->nHasBits) != 0 && (pThis->nHasBits & 1) != 0)
        nSize = static_cast<int>(VarintSize64(pThis->nValue)) + 1;
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return VarintSize32_14124F460(nSize) + nSize;
}
