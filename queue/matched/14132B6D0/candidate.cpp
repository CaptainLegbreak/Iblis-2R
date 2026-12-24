namespace
{
    // CodedOutputStream::VarintSize64. Its body is here so the caller sees which registers it leaves alone.
    // 0x00000001409F1FB0
    __declspec(noinline) unsigned sub_00000001409F1FB0(unsigned long long nValue)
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

inline unsigned Varint_000000014132B6D0(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Child_000000014132B6D0
{
    void* pVtbl;                        // 0x00
    int nCachedSize;                    // 0x08
};

struct Message_000000014132B6D0
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    unsigned long long nFirst;          // 0x38
    unsigned long long nSecond;         // 0x40
    unsigned long long nThird;          // 0x48
    Child_000000014132B6D0* pChild;     // 0x50
};

// ByteSize(): three optional 64-bit varints (fields 1 to 3) and an optional sub-message (field 4, by its cached
// size), plus the size already recorded at +0x10; stores the total as the cached size and returns it.
// 0x000000014132B6D0
unsigned sub_000000014132B6D0(Message_000000014132B6D0* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
            nTotal = 1 + sub_00000001409F1FB0(pThis->nFirst);
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
            nTotal += 1 + sub_00000001409F1FB0(pThis->nSecond);
        if (static_cast<unsigned char>(nFlags >> 2) & 1)
            nTotal += 1 + sub_00000001409F1FB0(pThis->nThird);
        if (static_cast<unsigned char>(nFlags >> 3) & 1)
        {
            unsigned nSize = pThis->pChild->nCachedSize;
            nTotal += 1 + (nSize + Varint_000000014132B6D0(nSize));
        }
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
