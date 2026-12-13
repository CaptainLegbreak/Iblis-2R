struct sub_0000000140B0E820_Reader
{
    char pad[12];
    int nPos;
    int nUnused10;
    int nLength;
    unsigned short* pBuffer;
};

// 0x0000000140B0E820
unsigned short sub_0000000140B0E820(sub_0000000140B0E820_Reader* pReader)
{
    int nPos = pReader->nPos;
    if (nPos < pReader->nLength)
    {
        unsigned short nChar = pReader->pBuffer[nPos];
        pReader->nPos = nPos + 1;
        return nChar;
    }
    return 0xFFFF;
}
