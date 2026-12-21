// 0x0000000140B9F900  measures a gzip member header: returns 1 when the bytes are not a gzip header (bad magic,
// method or reserved flags), 2 when the buffer ends inside the header, otherwise 0 with the header's length in
// *pHeaderLength (fixed part, extra field, file name, comment and header CRC as the flags say).

// 0x0000000140B9F900
int sub_0000000140B9F900(const unsigned char* pData, long long nLeft, long long* pHeaderLength)
{
    long long nSize = nLeft;
    if (nLeft < 10)
        return 2;
    if (pData[0] != 0x1F || pData[1] != 0x8B || pData[2] != 8)
        return 1;
    unsigned char nFlags = pData[3];
    if (nFlags & 0xE0)
        return 1;
    nLeft -= 10;
    pData += 10;
    if (nFlags & 4)
    {
        if (nLeft < 2)
            return 2;
        long long nExtra = pData[0] | ((long long)pData[1] << 8);
        if (nLeft < nExtra + 2)
            return 2;
        pData += 2;
        nLeft -= nExtra + 2;
        pData += nExtra;
    }
    if (nFlags & 8)
    {
        for (;;)
        {
            if (nLeft == 0)
                return 2;
            --nLeft;
            if (*pData == 0)
            {
                ++pData;
                break;
            }
            ++pData;
        }
    }
    if (nFlags & 0x10)
    {
        for (;;)
        {
            if (nLeft == 0)
                return 2;
            --nLeft;
            if (*pData == 0)
            {
                ++pData;
                break;
            }
            ++pData;
        }
    }
    if (nFlags & 2)
    {
        if (nLeft < 2)
            return 2;
        nLeft -= 2;
    }
    *pHeaderLength = nSize - nLeft;
    return 0;
}
