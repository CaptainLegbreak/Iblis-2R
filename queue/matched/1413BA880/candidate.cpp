// 0x00000001413BA880  ByteSize(): an optional 64-bit varint (field 1) and an optional 32-bit varint (field 2), plus
// the size already recorded at +0x10; stores the total as the cached size and returns it.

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

struct Message_1413BA880
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    unsigned long long nFirst;          // 0x38
    unsigned int nSecond;               // 0x40
};

inline unsigned Varint_1413BA880(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

// 0x00000001413BA880
unsigned sub_00000001413BA880(Message_1413BA880* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
            nTotal = 1 + sub_0000000140A6BCC0(pThis->nFirst);
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
            nTotal += 1 + Varint_1413BA880(pThis->nSecond);
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
