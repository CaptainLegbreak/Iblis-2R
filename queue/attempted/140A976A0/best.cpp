struct Entry_140A976A0
{
    unsigned short nKey;
    unsigned short nValue[2];
};

// 0x0000000140A976A0
Entry_140A976A0* sub_0000000140A976A0(char* pData)
{
    unsigned short nKey = 0;
    char* pTable = pData + *(unsigned int*)(pData + 4);
    unsigned short nHigh = *(unsigned short*)pTable;
    pTable += 2;
    Entry_140A976A0* pEntries = (Entry_140A976A0*)pTable;
    unsigned short nLow = 0;
    while (nLow < nHigh - 1)
    {
        unsigned short nMid = (unsigned short)((nLow + nHigh) >> 1);
        if (nKey >= pEntries[nMid].nKey)
            nLow = nMid;
        else
            nHigh = nMid;
    }
    return &pEntries[nLow];
}
