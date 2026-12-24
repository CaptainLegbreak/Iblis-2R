struct sub_0000000140A94980_Reader
{
    char pad[12];
    int nCurrent;
    int nPos;
    int nLength;
    unsigned short* pBuffer;
};

// 0x0000000140A94980
unsigned short sub_0000000140A94980(sub_0000000140A94980_Reader* pReader)
{
    int nPos = pReader->nPos;
    pReader->nCurrent = nPos;
    if (nPos < pReader->nLength)
        return pReader->pBuffer[nPos];
    return 0xFFFF;
}
