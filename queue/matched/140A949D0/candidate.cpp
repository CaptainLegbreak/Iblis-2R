struct sub_0000000140A949D0_Reader
{
    char pad[12];
    int nCurrent;
    int nStart;
    int nEnd;
    unsigned short* pBuffer;
};

// 0x0000000140A949D0
unsigned short sub_0000000140A949D0(sub_0000000140A949D0_Reader* pReader)
{
    int nPos = pReader->nEnd;
    pReader->nCurrent = nPos;
    if (nPos > pReader->nStart)
    {
        pReader->nCurrent = nPos - 1;
        return pReader->pBuffer[nPos - 1];
    }
    return 0xFFFF;
}
