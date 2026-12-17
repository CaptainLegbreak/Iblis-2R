struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

// A generated message with four optional fixed32/float fields.
struct Message_14118F530
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
};

int UnknownFieldsSize(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

static inline int ByteSize_14118F530(Message_14118F530* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nBits))
    {
        if (nBits & 1)
            nSize += 5;
        if (nBits & 2)
            nSize += 5;
        if (nBits & 4)
            nSize += 5;
        if (nBits & 8)
            nSize += 5;
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}

static inline int VarintSize32(unsigned int nValue)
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

// The message's size with its length prefix (WireFormatLite::MessageSizeNoVirtual).
// 0x14118F530
int sub_000000014118F530(Message_14118F530* pThis)
{
    int nSize = ByteSize_14118F530(pThis);
    return VarintSize32(nSize) + nSize;
}
