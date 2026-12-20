// A bit reader over [pData, pEnd): bits are read most significant first; reading past the end reports an error and
// yields 0.
struct BitReader_140E36840
{
    const unsigned char* pData;             // 0x00
    const unsigned char* pEnd;              // 0x08
    unsigned long long nBitPos;             // 0x10
    void* pContext;                         // 0x18
    void (*pfnOverrun)(void* pContext);     // 0x20
};

inline unsigned int ReadBit(BitReader_140E36840* pReader)
{
    unsigned long long nPos = pReader->nBitPos;
    const unsigned char* pByte = pReader->pData + (nPos >> 3);
    if (pByte < pReader->pEnd)
    {
        pReader->nBitPos = nPos + 1;
        unsigned char nShift = 7 - (unsigned char)(nPos & 7);
        return (*pByte >> nShift) & 1;
    }
    pReader->pfnOverrun(pReader->pContext);
    return 0;
}

// Reads a 3-bit field (after a skipped bit from version 2 on) and skips the bits that follow it; a value of 7 is only
// accepted for versions 1 and 3.
// 0x0000000140E36840
int sub_0000000140E36840(int nVersion, BitReader_140E36840* pReader)
{
    if (nVersion >= 2)
        ++pReader->nBitPos;
    unsigned int nValue = 0;
    for (int i = 2; i >= 0; --i)
        nValue |= ReadBit(pReader) << i;
    if (nValue == 7)
    {
        if (nVersion != 1 && nVersion != 3)
            return 0;
        ++pReader->nBitPos;
    }
    else
    {
        ++pReader->nBitPos;
        if (nVersion == 1 || nVersion == 3)
            pReader->nBitPos += 3;
    }
    return 1;
}
