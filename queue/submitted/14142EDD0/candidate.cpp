namespace
{
    // CodedOutputStream::VarintSize64. Its body is here so the caller sees which registers it leaves alone.
    // 0x0000000140A6BCC0
    __declspec(noinline) unsigned sub_0000000140A6BCC0(unsigned long long nValue)
    {
        if (nValue < (1ull << 35))
        {
            if (nValue < (1ull << 7))
                return 1;
            if (nValue < (1ull << 14))
                return 2;
            if (nValue < (1ull << 21))
                return 3;
            if (nValue < (1ull << 28))
                return 4;
            return 5;
        }
        if (nValue < (1ull << 42))
            return 6;
        if (nValue < (1ull << 49))
            return 7;
        if (nValue < (1ull << 56))
            return 8;
        if (nValue < (1ull << 63))
            return 9;
        return 10;
    }
}

inline unsigned Varint_14142EDD0(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14142EDD0
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    unsigned long long nSecond;         // 0x38 (field 2)
    String_14074CA20* pThird;           // 0x40 (field 3)
    unsigned int nFirst;                // 0x48 (field 1)
};

// ByteSize(): an optional uint32 (field 1), uint64 (field 2) and string (field 3), plus the size already recorded
// at +0x10; stores the total as the cached size and returns it.
// 0x000000014142EDD0
unsigned sub_000000014142EDD0(Message_14142EDD0* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
            nTotal = 1 + Varint_14142EDD0(pThis->nFirst);
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
            nTotal += 1 + sub_0000000140A6BCC0(pThis->nSecond);
        if (static_cast<unsigned char>(nFlags >> 2) & 1)
        {
            unsigned nSize = (unsigned)pThis->pThird->nSize;
            nTotal += 1 + (Varint_14142EDD0(nSize) + nSize);
        }
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
