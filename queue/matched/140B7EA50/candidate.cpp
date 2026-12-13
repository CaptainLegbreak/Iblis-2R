struct Stream_0000000140B7EA50 { char pad0[0x78]; long long nSize; char pad80[0x10]; long long nPosition; };

// 0x0000000140B7EA50
int sub_0000000140B7EA50(Stream_0000000140B7EA50* pStream, long long nOffset, int nOrigin)
{
    switch (nOrigin)
    {
    case 1:
        nOffset += pStream->nPosition;
        break;
    case 2:
        nOffset += pStream->nSize;
        break;
    }
    if (nOffset < 0 || nOffset > pStream->nSize)
    {
        return 1;
    }
    pStream->nPosition = nOffset;
    return 0;
}
