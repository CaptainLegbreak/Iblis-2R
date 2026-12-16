// 0x0000000140A044F0  reads a 10-byte big-endian record: an unsigned 16-bit value and four signed 16-bit values

struct Reader_140A044F0
{
    char aPad0[0x34];
    unsigned short nFlags;      // +0x34
    int nXMin;                  // +0x38
    int nYMin;                  // +0x3C
    int nXMax;                  // +0x40
    int nYMax;                  // +0x44
    char aPad48[0x120 - 0x48];
    const unsigned char* pCursor;   // +0x120
    const unsigned char* pEnd;      // +0x128
};

static inline unsigned short ReadU16(const unsigned char*& rpData)
{
    unsigned short nValue = (unsigned short)((unsigned short)(rpData[0] << 8) | rpData[1]);
    rpData += 2;
    return nValue;
}

static inline int ReadS16(const unsigned char*& rpData)
{
    rpData += 2;
    int nValue = (short)(rpData[-2] << 8) | rpData[-1];
    return nValue;
}

// 0x0000000140A044F0
int sub_0000000140A044F0(Reader_140A044F0* pReader)
{
    const unsigned char* pData = pReader->pCursor;
    if (pData + 10 > pReader->pEnd)
        return 0x14;
    pReader->nFlags = ReadU16(pData);
    pReader->nXMin = ReadS16(pData);
    pReader->nYMin = ReadS16(pData);
    pReader->nXMax = ReadS16(pData);
    pReader->nYMax = ReadS16(pData);
    pReader->pCursor = pData;
    return 0;
}
