struct Stream_0000000140B0ECE0
{
    char aPad[0xC];
    int nPosition;   // 0x0C
    int nStart;      // 0x10
    int nEnd;        // 0x14
    int Seek(int nOffset, int nOrigin);
};

// 0x0000000140B0ECE0
int Stream_0000000140B0ECE0::Seek(int nOffset, int nOrigin)
{
    switch (nOrigin)
    {
    case 0:
        nPosition = nStart + nOffset;
        break;
    case 1:
        nPosition += nOffset;
        break;
    case 2:
        nPosition = nEnd + nOffset;
        break;
    }
    int nCurrent = nPosition;
    if (nCurrent < nStart)
    {
        nPosition = nStart;
        return nStart;
    }
    if (nCurrent > nEnd)
    {
        nPosition = nEnd;
        return nEnd;
    }
    return nCurrent;
}
