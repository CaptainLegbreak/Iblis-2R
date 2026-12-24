// 0x0000000140DFCA60
void sub_0000000140DFCA60(const short* pBlock, short* pSum, int nStride)
{
    short nSum = 0;
    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
            nSum += pBlock[y * nStride + x];
    }
    *pSum = nSum;
}
