struct Reader_140AE0AA0
{
    char _pad00[0x08];
    unsigned int nFlags;            // 0x08
    char _pad0C[0x04];
    long long nPosition;            // 0x10
    char _pad18[0x04];
    int nEnd;                       // 0x1C
    char _pad20[0x0C];
    int nLimit;                     // 0x2C
    char _pad30[0x18];
    const unsigned short* pText;    // 0x48
    char _pad50[0x20];
    long long nLength;              // 0x70
};

// 0x0000000140AE0AA0
long long sub_0000000140AE0AA0(Reader_140AE0AA0* pReader)
{
    if (pReader->nLength >= 0)
    {
        return pReader->nLength;
    }
    const unsigned short* pText = pReader->pText;
    while (pText[pReader->nPosition] != 0)
    {
        ++pReader->nPosition;
    }
    pReader->nFlags &= ~2u;
    pReader->nLength = pReader->nPosition;
    pReader->nLimit = (int)pReader->nPosition;
    pReader->nEnd = (int)pReader->nPosition;
    return pReader->nPosition;
}
