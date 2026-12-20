struct String_1413C4940
{
    char* pData;            // 0x00
    unsigned int nSize;     // 0x08
};

struct Message_1413C4940
{
    void* pVtbl;                    // 0x00
    char* pUnknownFields;           // 0x08
    int nUnknownFieldsSize;         // 0x10
    char aPad14[0x1C];
    unsigned int nHasBits;          // 0x30
    int nCachedSize;                // 0x34
    String_1413C4940* pFirst;       // 0x38
    String_1413C4940* pSecond;      // 0x40
    String_1413C4940* pThird;       // 0x48
};

inline unsigned Varint_1413C4940(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

inline int VarintSize32_1413C4940(unsigned int nValue)
{
    int nSize;
    if (nValue < (1 << 7))
        nSize = 1;
    else if (nValue < (1 << 14))
        nSize = 2;
    else if (nValue < (1 << 21))
        nSize = 3;
    else
        nSize = nValue < (1 << 28) ? 4 : 5;
    return nSize;
}

inline int StringSize_1413C4940(const String_1413C4940* pString)
{
    return VarintSize32_1413C4940(pString->nSize) + static_cast<int>(pString->nSize);
}

// Serialized size of the message with its length prefix: three optional strings and the unknown fields; caches the size.
// 0x00000001413C4940
int sub_00000001413C4940(Message_1413C4940* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nHasBits))
    {
        if (nHasBits & 1)
            nTotal = 1 + StringSize_1413C4940(pThis->pFirst);
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
            nTotal += 1 + StringSize_1413C4940(pThis->pSecond);
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 1 + StringSize_1413C4940(pThis->pThird);
    }
    nTotal += pThis->nUnknownFieldsSize;
    pThis->nCachedSize = nTotal;
    return VarintSize32_1413C4940(static_cast<unsigned int>(nTotal)) + nTotal;
}
