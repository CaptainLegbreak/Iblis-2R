struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};

struct Message_141276890
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;                     // 0x14
    unsigned int nFixed;                 // 0x18 (field 1, fixed32)
    unsigned int nValue;                 // 0x1C (field 2, varint)
};

int sub_0000000140A6CFB0(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// The number of bytes a 32-bit varint takes.
inline int VarintSize32(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    if (nValue < 0x10000000)
        return 4;
    return 5;
}

// The message's serialized size (a fixed32 field 1 and a varint field 2, plus unknown fields), cached in the message.
// 0x0000000141276890
int sub_0000000141276890(Message_141276890* pThis)
{
    int nTotal = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
            nTotal += 5;
        if (nHasBits & 2)
            nTotal += 1 + VarintSize32(pThis->nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nTotal += sub_0000000140A6CFB0(&pThis->pUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
