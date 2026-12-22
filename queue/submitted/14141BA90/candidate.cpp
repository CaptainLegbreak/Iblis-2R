inline unsigned Varint_000000014141BA90(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Child_000000014141BA90
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    unsigned int nFirst;                // 0x38
    unsigned int nSecond;               // 0x3C

    // ByteSize(): two optional 32-bit varints (fields 1 and 2) plus the size already recorded at +0x10.
    __forceinline unsigned ByteSize()
    {
        unsigned nTotal = 0;
        unsigned nFlags = nHasBits;
        if (static_cast<unsigned char>(nFlags))
        {
            if (nFlags & 1)
                nTotal = 1 + Varint_000000014141BA90(nFirst);
            if (static_cast<unsigned char>(nFlags >> 1) & 1)
                nTotal += 1 + Varint_000000014141BA90(nSecond);
        }
        nTotal += nExtraSize;
        nCachedSize = nTotal;
        return nTotal;
    }
};

struct Message_000000014141BA90
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x20];
    unsigned int nCachedSize;           // 0x34
    Child_000000014141BA90** ppItems;   // 0x38
    int nItems;                         // 0x40
};

// ByteSize(): a repeated sub-message field (each child's ByteSize inlined, with its length prefix) plus the size
// already recorded at +0x10; stores the total as the cached size and returns it.
// 0x000000014141BA90
unsigned sub_000000014141BA90(Message_000000014141BA90* pThis)
{
    unsigned nTotal = pThis->nItems;
    for (int i = 0; i < pThis->nItems; i++)
    {
        unsigned nSize = pThis->ppItems[i]->ByteSize();
        nTotal += Varint_000000014141BA90(nSize) + nSize;
    }
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
