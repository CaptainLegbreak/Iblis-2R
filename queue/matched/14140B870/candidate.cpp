struct String_14140B870
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
};

struct Message_14140B870
{
    void* pVtbl;
    String_14140B870 tUnknownFields;    // 0x08
    char aUnk18[0x30 - 0x18];
    unsigned int nHasBits;              // 0x30
    int nCachedSize;                    // 0x34
    String_14140B870* pBytes;           // 0x38
    unsigned long long nValue;          // 0x40

    bool HasBit(int n) const { return ((nHasBits >> n) & 1) != 0; }
    int ByteSize();
};

static __declspec(noinline) unsigned int VarintSize64(unsigned long long nValue);

// Defined in-unit for LTCG IPRA (preserves r8-r10).
// 0x0000000140A6BCC0
static unsigned int VarintSize64(unsigned long long nValue)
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

inline int VarintSize32_14140B870(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    if (nValue < (1 << 14))
        return 2;
    if (nValue < (1 << 21))
        return 3;
    if (nValue < (1 << 28))
        return 4;
    return 5;
}

// Lite message size: a one-byte fixed field, a bytes field and a uint64 field (each with a one-byte tag, when set)
// plus the unknown-field bytes; caches the total.
// 0x000000014140B870
int Message_14140B870::ByteSize()
{
    int nTotal = 0;
    if (nHasBits & 0xFF)
    {
        if (HasBit(0))
        {
            nTotal += 1 + 1;
        }
        if (HasBit(1))
        {
            nTotal += 1 + static_cast<int>(pBytes->nSize + VarintSize32_14140B870(static_cast<unsigned int>(pBytes->nSize)));
        }
        if (HasBit(2))
        {
            nTotal += 1 + VarintSize64(nValue);
        }
    }
    nTotal += static_cast<int>(tUnknownFields.nSize);
    nCachedSize = nTotal;
    return nTotal;
}
