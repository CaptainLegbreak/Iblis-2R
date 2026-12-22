inline unsigned Varint_1414295A0(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Child_1414295A0
{
    void* pVtbl;                    // 0x00
    unsigned nCachedSize;           // 0x08
};

struct Message_1414295A0
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned nHasBits;              // 0x30
    int nCachedSize;                // 0x34
    Child_1414295A0* pFirst;        // 0x38
    Child_1414295A0* pSecond;       // 0x40
    Child_1414295A0** ppElements;   // 0x48
    int nElements;                  // 0x50
};

// ByteSize(): two optional sub-messages (fields 1 and 2) and a repeated sub-message field, each by its cached size,
// plus the unknown fields; stores the total as the cached size and returns it.
// 0x00000001414295A0
int sub_00000001414295A0(Message_1414295A0* pThis)
{
    int nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    if (static_cast<unsigned char>(nFlags))
    {
        if (nFlags & 1)
        {
            unsigned nSize = pThis->pFirst->nCachedSize;
            nTotal = 1 + (nSize + Varint_1414295A0(nSize));
        }
        if (static_cast<unsigned char>(nFlags >> 1) & 1)
        {
            unsigned nSize = pThis->pSecond->nCachedSize;
            nTotal += 1 + (nSize + Varint_1414295A0(nSize));
        }
    }
    int nCount = pThis->nElements;
    nTotal += nCount;
    if (nCount > 0)
    {
        Child_1414295A0** ppElement = pThis->ppElements;
        for (unsigned long long n = static_cast<unsigned>(nCount); n; --n, ++ppElement)
        {
            unsigned nSize = (*ppElement)->nCachedSize;
            nTotal += nSize + Varint_1414295A0(nSize);
        }
    }
    nTotal += pThis->nUnknownFieldsSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
