struct Unknown_14074CA20
{
    char prefix[8];
    unsigned long long count;
};

int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Message_1407189B0
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    int nCachedSize;                    // 0x14
    int nInt;                           // 0x18
    char pad1C[4];
    unsigned int nUInt;                 // 0x20
};

inline unsigned int VarintSize32_1407189B0(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

inline unsigned int Int32Size_1407189B0(int nValue)
{
    if (nValue < 0)
        return 10;
    return VarintSize32_1407189B0(nValue);
}

// Message size (two one-byte fields, an int32 and a uint32, plus the unknown fields), cached, returned with the
// size of its length prefix added.
// 0x00000001407189B0
unsigned int sub_00000001407189B0(Message_1407189B0* pMessage)
{
    unsigned int nTotal = 0;
    unsigned int nHasBits = pMessage->nHasBits;
    if (static_cast<unsigned char>(nHasBits))
    {
        if (nHasBits & 1)
            nTotal += 2;
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
            nTotal += 1 + Int32Size_1407189B0(pMessage->nInt);
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 2;
        if (static_cast<unsigned char>(nHasBits >> 3) & 1)
            nTotal += 1 + VarintSize32_1407189B0(pMessage->nUInt);
    }
    if (pMessage->pUnknown && pMessage->pUnknown->count)
        nTotal += Size(&pMessage->pUnknown);
    pMessage->nCachedSize = nTotal;
    return VarintSize32_1407189B0(nTotal) + nTotal;
}
