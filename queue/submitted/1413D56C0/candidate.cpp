inline unsigned Varint_00000001413D56C0(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Child_00000001413D56C0
{
    void* pVtbl;                        // 0x00
    unsigned int nCachedSize;           // 0x08
};

struct Message_00000001413D56C0
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    unsigned int nFirst;                // 0x38
    unsigned int nSecond;               // 0x3C
    Child_00000001413D56C0* pChild;     // 0x40
};

// ByteSize(): two optional 32-bit varints (fields 1 and 2) and an optional sub-message (field 3, by its cached
// size), plus the size already recorded at +0x10; stores the total as the cached size and returns it.
// 0x00000001413D56C0
unsigned sub_00000001413D56C0(Message_00000001413D56C0* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
            nTotal = 1 + Varint_00000001413D56C0(pThis->nFirst);
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
            nTotal += 1 + Varint_00000001413D56C0(pThis->nSecond);
        if (static_cast<unsigned char>(nFlags >> 2) & 1)
        {
            unsigned nSize = pThis->pChild->nCachedSize;
            nTotal += 1 + (nSize + Varint_00000001413D56C0(nSize));
        }
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
