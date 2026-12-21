struct Sub_1413D36E0
{
    void* pVtbl;                            // 0x00
    int nCachedSize;                        // 0x08
};

struct Message_1413D36E0
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char _unk0x14[0x1C];                    // 0x14
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    Sub_1413D36E0* pSub;                    // 0x38
    unsigned int nValue;                    // 0x40

    int ByteSize();
};

inline int VarintSize32_1413D36E0(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

// ByteSize: the sub-message (tag, length, body) and the unsigned field (tag, varint) when present, plus the
// unknown fields; caches the total at +0x34.
// 0x00000001413D36E0
int Message_1413D36E0::ByteSize()
{
    Message_1413D36E0* pThis = this;
    int nTotal = 0;
    unsigned int nBits = pThis->nHasBits;
    if ((unsigned char)nBits)
    {
        if ((unsigned char)nBits & 1)
        {
            int nSize = pThis->pSub->nCachedSize;
            nTotal = 1 + VarintSize32_1413D36E0(nSize) + nSize;
        }
        nBits >>= 1;
        if ((unsigned char)nBits & 1)
            nTotal += 1 + VarintSize32_1413D36E0(pThis->nValue);
    }
    nTotal += pThis->nUnknownSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
