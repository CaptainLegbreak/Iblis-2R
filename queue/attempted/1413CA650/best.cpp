unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0

struct Message_1413CA650
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    unsigned int nField1;                   // 0x38
    unsigned int nField2;                   // 0x3C
    unsigned long long nField3;             // 0x40
};

// CodedOutputStream::VarintSize32.
static inline int VarintSize32_1413CA650(unsigned int nValue)
{
    if (nValue < (1u << 7))
        return 1;
    else if (nValue < (1u << 14))
        return 2;
    else if (nValue < (1u << 21))
        return 3;
    else if (nValue < (1u << 28))
        return 4;
    else
        return 5;
}

// Lite ByteSize: two optional uint32 fields, one optional uint64 field, the unknown bytes; caches the total.
// 0x00000001413CA650
int sub_00000001413CA650(Message_1413CA650* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal += 1 + VarintSize32_1413CA650(pThis->nField1);
        if (pThis->nHasBits & 2)
            nTotal += 1 + VarintSize32_1413CA650(pThis->nField2);
        if (pThis->nHasBits & 4)
            nTotal += 1 + VarintSize64(pThis->nField3);
    }
    nTotal += pThis->nUnknownSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
