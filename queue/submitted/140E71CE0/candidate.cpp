// 0x0000000140E71CE0
int sub_0000000140E71CE0(const unsigned char* pPixels, int nStride)
{
    int nSum = 0;
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
            nSum += pPixels[x];
        pPixels += nStride;
    }
    return (nSum + 8) >> 4;
}
