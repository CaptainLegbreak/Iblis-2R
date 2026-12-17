struct UnknownFields_141295F70
{
    void* p00;
    void* pCount;                           // 0x08
};

struct Metadata_141295F70
{
    UnknownFields_141295F70* pFields;
    int Size();   // 0x0000000140A6CFB0
};

static __declspec(noinline) // Defined in-unit for LTCG IPRA (preserves r8/r9).
// 0x0000000140A6BCC0
unsigned int VarintSize64(unsigned long long nValue)
{
    if (nValue < (1ULL << 35))
    {
        if (nValue < (1ULL << 7)) return 1;
        if (nValue < (1ULL << 14)) return 2;
        if (nValue < (1ULL << 21)) return 3;
        return nValue < (1ULL << 28) ? 4 : 5;
    }
    if (nValue < (1ULL << 42)) return 6;
    if (nValue < (1ULL << 49)) return 7;
    if (nValue < (1ULL << 56)) return 8;
    return nValue < (1ULL << 63) ? 9 : 10;
}

struct Message_141295F70
{
    void* pVtbl;                            // 0x00
    Metadata_141295F70 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nFirst;              // 0x18
    unsigned long long nSecond;             // 0x20
};

// Protobuf size of the message with two optional 64-bit varints, cached, plus the length prefix it needs when
// embedded.
// 0x0000000141295F70
int sub_0000000141295F70(Message_141295F70* pThis)
{
    int nTotal = 0;
    unsigned int nBits = pThis->nHasBits;
    if (nBits & 0xFF)
    {
        if (nBits & 1)
            nTotal = VarintSize64(pThis->nFirst) + 1;
        if ((nBits >> 1) & 1)
            nTotal += VarintSize64(pThis->nSecond) + 1;
    }
    if (pThis->tMetadata.pFields && pThis->tMetadata.pFields->pCount)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    unsigned int nSize = nTotal;
    if (nSize < 0x80)
        return 1 + nSize;
    if (nSize < 0x4000)
        return 2 + nSize;
    if (nSize < 0x200000)
        return 3 + nSize;
    return (nSize < 0x10000000 ? 4 : 5) + nSize;
}
