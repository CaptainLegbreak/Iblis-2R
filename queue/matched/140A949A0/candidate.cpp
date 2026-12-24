// Reads the next 16-bit unit from a buffer cursor, or returns 0xFFFF at the end.
struct Reader140A949A0
{
    char unk0x00[0xc];
    int nPos;                   // +0x0C
    int nStart;                 // +0x10
    int nEnd;                   // +0x14
    unsigned short* pData;      // +0x18
};

// 0x0000000140A949A0
int sub_0000000140A949A0(Reader140A949A0* pReader)
{
    pReader->nPos = pReader->nStart;
    if (pReader->nPos < pReader->nEnd)
        return pReader->pData[pReader->nPos++];
    return 0xffff;
}
