// 0x0000000140E80D30
void sub_0000000140E80D30(const short* pBlock, short* pSum, int nStride)
{
    short nSum = 0;
    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
            nSum += pBlock[y * nStride + x];
    }
    *pSum = nSum;
}
