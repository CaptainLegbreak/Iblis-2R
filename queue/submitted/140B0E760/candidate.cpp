struct sub_0000000140B0E760_Reader
{
    char pad[12];
    int nCurrent;
    int nStart;
    int nEnd;
    unsigned short* pBuffer;
};

// 0x0000000140B0E760
unsigned short sub_0000000140B0E760(sub_0000000140B0E760_Reader* pReader)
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
