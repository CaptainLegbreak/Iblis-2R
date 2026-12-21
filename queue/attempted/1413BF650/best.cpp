// 0x00000001413BF650  ByteSize(): three optional sub-messages (fields 1-3), each holding two optional one-byte
// fields; each sub-message falls back to the default instance when unset. Stores the cached size and returns it.

struct SubMessage_1413BF650
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
};

struct Message_1413BF650
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    SubMessage_1413BF650* pFirst;       // 0x38
    SubMessage_1413BF650* pSecond;      // 0x40
    SubMessage_1413BF650* pThird;       // 0x48
};

extern Message_1413BF650* g_0000000141E10628;

inline unsigned Varint_1413BF650(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

inline unsigned LengthDelimited_1413BF650(unsigned n)
{
    return Varint_1413BF650(n) + n;
}

inline unsigned SubByteSize_1413BF650(SubMessage_1413BF650* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        nTotal = (nFlags & 1) * 2;
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
            nTotal += 2;
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}

// 0x00000001413BF650
unsigned sub_00000001413BF650(Message_1413BF650* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        Message_1413BF650* pDefault = g_0000000141E10628;
        if (nFlags & 1)
        {
            SubMessage_1413BF650* pSub = pThis->pFirst ? pThis->pFirst : pDefault->pFirst;
            nTotal += 1 + LengthDelimited_1413BF650(SubByteSize_1413BF650(pSub));
            nFlags = pThis->nHasBits;
        }
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
        {
            SubMessage_1413BF650* pSub = pThis->pSecond ? pThis->pSecond : pDefault->pSecond;
            nTotal += 1 + LengthDelimited_1413BF650(SubByteSize_1413BF650(pSub));
            nFlags = pThis->nHasBits;
        }
        if (static_cast<unsigned char>(nFlags >> 2) & 1)
        {
            SubMessage_1413BF650* pSub = pThis->pThird ? pThis->pThird : pDefault->pThird;
            nTotal += 1 + LengthDelimited_1413BF650(SubByteSize_1413BF650(pSub));
        }
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
