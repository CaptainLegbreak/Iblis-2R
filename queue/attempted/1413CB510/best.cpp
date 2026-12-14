// 0x00000001413CB510: ByteSize() of a generated message with two string fields.

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
};

struct Message_1413CB510
{
    const void* pVtbl;                      // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char aUnk18[0x18];
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pA;              // 0x38
    ProtoString_1413B9650* pB;              // 0x40
};

int sub_0000000140A6BCC0(ProtoString_1413B9650* pString);

static inline int VarintSize32(unsigned int nValue)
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

// 0x00000001413CB510
int sub_00000001413CB510(Message_1413CB510* pThis)
{
    int nTotal = 0;
    if (pThis->aHasBits[0] & 0xFF)
    {
        if (pThis->aHasBits[0] & 1)
        {
            unsigned int nSize = (unsigned int)pThis->pA->nSize;
            nTotal += 1 + VarintSize32(nSize) + nSize;
        }
        if (pThis->aHasBits[0] & 2)
            nTotal += 1 + sub_0000000140A6BCC0(pThis->pB);
    }
    nTotal += (int)pThis->tUnknown.nSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
