inline unsigned Varint_141341380(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

inline unsigned StringSize_141341380(const String_1406DCD20* pValue)
{
    unsigned nSize = (unsigned)pValue->nSize;
    return Varint_141341380(((unsigned)pValue->nSize)) + nSize;
}

struct Message_141341380
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    String_1406DCD20** ppValues;        // 0x38 (field 1, repeated)
    int nValues;                        // 0x40
    char aUnk44[0x0C];
    String_1406DCD20* pSecond;          // 0x50 (field 2)
    String_1406DCD20* pThird;           // 0x58 (field 3)

    bool HasFlag(int n) const { return (nHasBits >> n) & 1; }
};

// ByteSize(): a repeated string (field 1) and two optional strings (fields 2 and 3), plus the size already recorded
// at +0x10; stores the total as the cached size and returns it.
// 0x0000000141341380
unsigned sub_0000000141341380(Message_141341380* pThis)
{
    unsigned nTotal = 0;
    if (pThis->nHasBits & (0xffu << (1 % 32)))
    {
        if (pThis->HasFlag(1))
            nTotal += 1 + StringSize_141341380(pThis->pSecond);
        if (pThis->HasFlag(2))
            nTotal += 1 + StringSize_141341380(pThis->pThird);
    }
    nTotal += 1 * pThis->nValues;
    for (int i = 0; i < pThis->nValues; ++i)
        nTotal += StringSize_141341380(pThis->ppValues[i]);
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
