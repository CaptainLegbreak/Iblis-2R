inline unsigned Varint_14139A770(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Child_14139A770
{
    void* pVtbl;                    // 0x00
    unsigned nCachedSize;           // 0x08
};

struct Message_14139A770
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned nHasBits;              // 0x30
    int nCachedSize;                // 0x34
    Child_14139A770* pFirst;        // 0x38
    Child_14139A770* pSecond;       // 0x40
    Child_14139A770** ppElements;   // 0x48
    int nElements;                  // 0x50
};

// ByteSize(): two optional sub-messages (fields 1 and 2) and a repeated sub-message field, each by its cached size,
// plus the unknown fields; stores the total as the cached size and returns it.
// 0x000000014139A770
int sub_000000014139A770(Message_14139A770* pThis)
{
    int nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
        {
            unsigned nSize = pThis->pFirst->nCachedSize;
            nTotal = 1 + (nSize + Varint_14139A770(nSize));
        }
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
        {
            unsigned nSize = pThis->pSecond->nCachedSize;
            nTotal += 1 + (nSize + Varint_14139A770(nSize));
        }
    }
    int nCount = pThis->nElements;
    nTotal += nCount;
    if (nCount > 0)
    {
        Child_14139A770** ppElement = pThis->ppElements;
        for (unsigned long long n = static_cast<unsigned>(nCount); n; --n, ++ppElement)
        {
            unsigned nSize = (*ppElement)->nCachedSize;
            nTotal += nSize + Varint_14139A770(nSize);
        }
    }
    nTotal += pThis->nUnknownFieldsSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
