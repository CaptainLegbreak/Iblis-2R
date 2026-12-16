struct ProtoMsg_1413BBA80
{
    char _pad00[0x10];
    int nBase;
    char _pad14[0x30 - 0x14];
    unsigned int nHasBits;
    int nCachedSize;
    unsigned long long nField;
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

// 0x00000001413BBA80
int sub_00000001413BBA80(ProtoMsg_1413BBA80* pMsg)
{
    int nTotal = 0;
    unsigned int nBits = pMsg->nHasBits;
    if (static_cast<unsigned char>((nBits & 0x000000ffu) != 0) & static_cast<unsigned char>(nBits))
    {
        nTotal += 1 + VarintSize64(pMsg->nField);
    }
    nTotal += pMsg->nBase;
    pMsg->nCachedSize = nTotal;
    return nTotal;
}
