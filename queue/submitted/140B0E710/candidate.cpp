struct sub_0000000140B0E710_Reader
{
    char pad[12];
    int nCurrent;
    int nPos;
    int nLength;
    unsigned short* pBuffer;
};

// 0x0000000140B0E710
unsigned short sub_0000000140B0E710(sub_0000000140B0E710_Reader* pReader)
{
    int nPos = pReader->nPos;
    pReader->nCurrent = nPos;
    if (nPos < pReader->nLength)
        return pReader->pBuffer[nPos];
    return 0xFFFF;
}
